import XCTest
@testable import ProxyCore

final class SharedStoreTests: XCTestCase {
    func testRoundTripConfigAndRuntime() throws {
        let root = FileManager.default.temporaryDirectory.appendingPathComponent(UUID().uuidString)
        let store = SharedStore(root: root)
        try store.writeConfig("[Settings]\nbypass-system-proxy = true\n")
        XCTAssertEqual(try store.readConfig(), "[Settings]\nbypass-system-proxy = true\n")
        let state = RuntimeState(connected: false, nodeName: nil, lastError: "当前环境不能建立 Packet Tunnel")
        try store.writeRuntime(state)
        XCTAssertEqual(try store.readRuntime(), state)
    }
}
