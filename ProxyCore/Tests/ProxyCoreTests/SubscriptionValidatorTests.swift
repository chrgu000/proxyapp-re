import XCTest
@testable import ProxyCore

final class SubscriptionValidatorTests: XCTestCase {
    func testAcceptsINIAndShareLinkList() throws {
        let ini = """
        [Settings]
        [Routing]
        FINAL,PROXY
        [Hosts]
        [Rewrites]
        """
        let iniPayload = try SubscriptionValidator.validate(ini)
        XCTAssertEqual(iniPayload.kind, .config)

        let links = """
        socks5://127.0.0.1:1080#a
        hy2://secret@example.com:443#b
        """
        let nodePayload = try SubscriptionValidator.validate(links)
        XCTAssertEqual(nodePayload.kind, .nodes)
        XCTAssertEqual(nodePayload.nodes.count, 2)
    }

    func testRejectsInvalidSubscriptionWithoutPayload() {
        XCTAssertThrowsError(try SubscriptionValidator.validate("not a config"))
    }
}
