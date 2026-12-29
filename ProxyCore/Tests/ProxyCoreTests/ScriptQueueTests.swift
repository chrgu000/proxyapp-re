import XCTest
@testable import ProxyCore

final class ScriptQueueTests: XCTestCase {
    func testScriptsRunSeriallyAndFailureDoesNotStopQueue() async {
        let queue = ScriptQueue()
        async let first = queue.enqueue(name: "a", source: "1+1")
        async let second = queue.enqueue(name: "b", source: "throw new Error('boom')")
        let results = await [first, second]
        XCTAssertEqual(results[0].output, "2")
        XCTAssertNotNil(results[1].error)
        let third = await queue.enqueue(name: "c", source: "'ok'")
        XCTAssertEqual(third.output, "ok")
    }
}
