import AppIntents
import ProxyCore

struct ConnectIntent: AppIntent {
    static var title: LocalizedStringResource = "连接 ProxyApp"

    func perform() async throws -> some IntentResult {
        try SharedStore.resolved().writeRuntime(RuntimeState(connected: false, nodeName: nil, lastError: "请在主程序中完成连接"))
        return .result()
    }
}

struct DisconnectIntent: AppIntent {
    static var title: LocalizedStringResource = "断开 ProxyApp"

    func perform() async throws -> some IntentResult {
        try SharedStore.resolved().writeRuntime(RuntimeState(connected: false, nodeName: nil, lastError: nil))
        return .result()
    }
}

struct ProxyShortcuts: AppShortcutsProvider {
    static var appShortcuts: [AppShortcut] {
        AppShortcut(intent: ConnectIntent(), phrases: ["连接 \(.applicationName)"], shortTitle: "连接", systemImageName: "bolt")
        AppShortcut(intent: DisconnectIntent(), phrases: ["断开 \(.applicationName)"], shortTitle: "断开", systemImageName: "bolt.slash")
    }
}
