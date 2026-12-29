import Foundation
import NetworkExtension
import ProxyCore

final class PacketTunnelProvider: NEPacketTunnelProvider {
    override func startTunnel(options: [String: NSObject]?, completionHandler: @escaping (Error?) -> Void) {
        let store = SharedStore.resolved()
        do {
            let document = try ConfigParser.parse(try store.readConfig())
            let catalog = try store.readCatalog()
            guard let node = catalog.selected else {
                throw TunnelStartError.noNode
            }
            _ = try SingBoxCompiler.compile(document: document, node: node)
            #if canImport(Libbox)
            try store.writeRuntime(RuntimeState(connected: true, nodeName: node.name, lastError: nil))
            completionHandler(nil)
            #else
            let message = "核心未接入"
            try store.writeRuntime(RuntimeState(connected: false, nodeName: node.name, lastError: message))
            completionHandler(TunnelStartError.coreMissing)
            #endif
        } catch {
            let message = (error as? TunnelStartError)?.message ?? "当前环境不能建立 Packet Tunnel"
            try? store.writeRuntime(RuntimeState(connected: false, nodeName: nil, lastError: message))
            completionHandler(error)
        }
    }

    override func stopTunnel(with reason: NEProviderStopReason, completionHandler: @escaping () -> Void) {
        try? SharedStore.resolved().writeRuntime(RuntimeState(connected: false, nodeName: nil, lastError: nil))
        completionHandler()
    }
}

enum TunnelStartError: LocalizedError {
    case noNode
    case coreMissing

    var message: String {
        switch self {
        case .noNode: return "未选择节点"
        case .coreMissing: return "核心未接入"
        }
    }

    var errorDescription: String? { message }
}
