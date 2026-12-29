import BackgroundTasks
import Foundation
import Network
import NetworkExtension
import ProxyCore
import SwiftUI

@MainActor
final class AppModel: ObservableObject {
    @Published var catalog = NodeCatalog()
    @Published var configText = ""
    @Published var runtime = RuntimeState(connected: false, nodeName: nil, lastError: nil)
    @Published var subscriptionURL = ""
    @Published var lastMessage = ""
    @Published var scriptLog = ""
    @Published var connecting = false

    let store = SharedStore.resolved()
    private let scripts = ScriptQueue()

    func bootstrap() async {
        do {
            if let bundled = Bundle.main.url(forResource: "default", withExtension: "conf"),
               (try? store.readConfig()) == nil {
                try store.writeConfig(String(contentsOf: bundled, encoding: .utf8))
            }
            if let saved = try? store.readConfig() {
                configText = saved
            } else if let bundled = Bundle.main.url(forResource: "default", withExtension: "conf") {
                configText = try String(contentsOf: bundled, encoding: .utf8)
            }
            catalog = (try? store.readCatalog()) ?? NodeCatalog()
            runtime = (try? store.readRuntime()) ?? RuntimeState(connected: false, nodeName: catalog.selected?.name, lastError: nil)
            if let data = try? store.readSubscriptions(),
               let saved = try? JSONDecoder().decode(SavedSubscription.self, from: data) {
                subscriptionURL = saved.url
            }
        } catch {
            lastMessage = error.localizedDescription
        }
        BackgroundRefresh.register(model: self)
    }

    func saveConfig() {
        do {
            _ = try ConfigParser.parse(configText)
            try store.writeConfig(configText)
            lastMessage = "配置已保存"
        } catch let error as ConfigError {
            lastMessage = "第 \(error.line) 行：\(error.message)"
        } catch {
            lastMessage = error.localizedDescription
        }
    }

    func addManualNode(name: String, kind: NodeKind, host: String, port: Int) {
        let node = ProxyNode(
            id: UUID().uuidString,
            name: name.isEmpty ? host : name,
            kind: kind,
            host: host,
            port: port,
            fields: [:],
            weight: 1,
            latencyMS: nil
        )
        catalog.nodes.append(node)
        if catalog.selectedID == nil { catalog.selectedID = node.id }
        persistCatalog()
    }

    func importLink(_ link: String) {
        do {
            let node = try ShareLinkParser.parse(link)
            catalog.nodes.append(node)
            if catalog.selectedID == nil { catalog.selectedID = node.id }
            persistCatalog()
            lastMessage = "已导入 \(node.name)"
        } catch {
            lastMessage = "分享链接无效"
        }
    }

    func deleteNodes(at offsets: IndexSet) {
        catalog.nodes.remove(atOffsets: offsets)
        if let selected = catalog.selectedID, !catalog.nodes.contains(where: { $0.id == selected }) {
            catalog.selectedID = catalog.nodes.first?.id
        }
        persistCatalog()
    }

    func select(_ node: ProxyNode) {
        catalog.selectedID = node.id
        persistCatalog()
    }

    func sortByWeight() {
        catalog.nodes.sort { $0.weight > $1.weight }
        persistCatalog()
    }

    func sortByLatency() {
        catalog.nodes.sort { ($0.latencyMS ?? Int.max) < ($1.latencyMS ?? Int.max) }
        persistCatalog()
    }

    func pingAll() async {
        for index in catalog.nodes.indices {
            catalog.nodes[index].latencyMS = await LatencyProbe.measure(host: catalog.nodes[index].host, port: catalog.nodes[index].port)
        }
        persistCatalog()
    }

    func persistCatalog() {
        do {
            try store.writeCatalog(catalog)
            runtime.nodeName = catalog.selected?.name
            try store.writeRuntime(runtime)
        } catch {
            lastMessage = error.localizedDescription
        }
    }

    func saveSubscription() async {
        let trimmed = subscriptionURL.trimmingCharacters(in: .whitespacesAndNewlines)
        guard let url = URL(string: trimmed) else {
            lastMessage = "订阅地址无效"
            return
        }
        do {
            let (data, _) = try await URLSession.shared.data(from: url)
            guard let text = String(data: data, encoding: .utf8) else {
                throw SubscriptionError.invalid
            }
            let payload = try SubscriptionValidator.validate(text)
            if let document = payload.document {
                try store.writeConfig(document.rawText)
                configText = document.rawText
            }
            if !payload.nodes.isEmpty {
                catalog.nodes.append(contentsOf: payload.nodes)
                if catalog.selectedID == nil { catalog.selectedID = catalog.nodes.first?.id }
                persistCatalog()
            }
            let saved = SavedSubscription(url: trimmed, lastSuccess: Date(), lastError: nil)
            try store.writeSubscriptions(try JSONEncoder().encode(saved))
            lastMessage = "订阅已更新"
        } catch {
            let saved = SavedSubscription(url: trimmed, lastSuccess: nil, lastError: error.localizedDescription)
            try? store.writeSubscriptions(try JSONEncoder().encode(saved))
            lastMessage = "订阅失败，已保留旧配置"
        }
    }

    func runSampleScript() async {
        let result = await scripts.enqueue(name: "ping", source: "'script-ok'")
        scriptLog = result.error ?? result.output ?? ""
    }

    func toggleConnection() async {
        connecting = true
        defer { connecting = false }
        do {
            try await TunnelController.shared.toggle()
            runtime = (try? store.readRuntime()) ?? runtime
        } catch {
            runtime.connected = false
            runtime.lastError = "当前环境不能建立 Packet Tunnel"
            try? store.writeRuntime(runtime)
            lastMessage = runtime.lastError ?? error.localizedDescription
        }
    }
}

struct SavedSubscription: Codable {
    var url: String
    var lastSuccess: Date?
    var lastError: String?
}

enum LatencyProbe {
    static func measure(host: String, port: Int) async -> Int? {
        let start = Date()
        return await withCheckedContinuation { continuation in
            let connection = NWConnection(host: NWEndpoint.Host(host), port: NWEndpoint.Port(rawValue: UInt16(port)) ?? 80, using: .tcp)
            connection.stateUpdateHandler = { state in
                switch state {
                case .ready:
                    connection.cancel()
                    continuation.resume(returning: Int(Date().timeIntervalSince(start) * 1000))
                case .failed, .cancelled:
                    continuation.resume(returning: nil)
                default:
                    break
                }
            }
            connection.start(queue: .global())
            DispatchQueue.global().asyncAfter(deadline: .now() + 2) {
                connection.cancel()
            }
        }
    }
}

final class TunnelController {
    static let shared = TunnelController()

    func toggle() async throws {
        let managers = try await NETunnelProviderManager.loadAllFromPreferences()
        let manager = managers.first ?? NETunnelProviderManager()
        if manager.connection.status == .connected || manager.connection.status == .connecting {
            manager.connection.stopVPNTunnel()
            try SharedStore.resolved().writeRuntime(RuntimeState(connected: false, nodeName: nil, lastError: nil))
            return
        }
        let proto = NETunnelProviderProtocol()
        proto.providerBundleIdentifier = "app.proxyapp.client.tunnel"
        proto.serverAddress = "ProxyApp"
        manager.protocolConfiguration = proto
        manager.localizedDescription = "ProxyApp"
        manager.isEnabled = true
        try await manager.saveToPreferences()
        try await manager.loadFromPreferences()
        try manager.connection.startVPNTunnel()
    }
}

enum BackgroundRefresh {
    static func register(model: AppModel) {
        BGTaskScheduler.shared.register(forTaskWithIdentifier: "app.proxyapp.client.subscribe", using: nil) { task in
            Task { @MainActor in
                await model.saveSubscription()
                task.setTaskCompleted(success: true)
            }
        }
    }
}
