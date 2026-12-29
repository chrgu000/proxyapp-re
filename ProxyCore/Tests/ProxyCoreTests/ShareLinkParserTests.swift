import XCTest
@testable import ProxyCore

final class ShareLinkParserTests: XCTestCase {
    func testParsesSocksAndHy2Links() throws {
        let socks = try ShareLinkParser.parse("socks5://127.0.0.1:1080#local")
        XCTAssertEqual(socks.kind, .socks5)
        XCTAssertEqual(socks.host, "127.0.0.1")
        XCTAssertEqual(socks.port, 1080)
        XCTAssertEqual(socks.name, "local")

        let hy2 = try ShareLinkParser.parse("hy2://secret@example.com:443#edge")
        XCTAssertEqual(hy2.kind, .hysteria2)
        XCTAssertEqual(hy2.fields["password"], "secret")
        XCTAssertEqual(hy2.host, "example.com")
        XCTAssertEqual(hy2.port, 443)
    }

    func testParsesVlessTrojanAndShadowsocks() throws {
        let vless = try ShareLinkParser.parse("vless://11111111-1111-1111-1111-111111111111@node.test:443?security=tls#v")
        XCTAssertEqual(vless.kind, .vless)
        XCTAssertEqual(vless.fields["uuid"], "11111111-1111-1111-1111-111111111111")

        let trojan = try ShareLinkParser.parse("trojan://pass@node.test:443#t")
        XCTAssertEqual(trojan.kind, .trojan)
        XCTAssertEqual(trojan.fields["password"], "pass")

        let ss = try ShareLinkParser.parse("ss://aes-128-gcm:secret@node.test:8388#s")
        XCTAssertEqual(ss.kind, .shadowsocks)
        XCTAssertEqual(ss.fields["method"], "aes-128-gcm")
        XCTAssertEqual(ss.fields["password"], "secret")
    }
}
