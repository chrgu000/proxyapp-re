import Foundation
import ProxyCore

final class IntentHandler: NSObject {
    func currentStatus() -> String {
        let state = (try? SharedStore.resolved().readRuntime()) ?? RuntimeState(connected: false, nodeName: nil, lastError: nil)
        return state.connected ? "已连接" : "未连接"
    }
}
