import XCTest
@testable import ProxyCore

final class SingBoxCompilerTests: XCTestCase {
    func testCompilerOmitsRewritesAndMapsSelectedNode() throws {
        let doc = try ConfigParser.parse("[Settings]\ndns-server = system\n[Routing]\nFINAL,PROXY\n[Hosts]\nlocalhost=127.0.0.1\n[Rewrites]\n^http://a.test http://b.test 302\n")
        let node = ProxyNode(
            id: "1",
            name: "local",
            kind: .socks5,
            host: "127.0.0.1",
            port: 1080,
            fields: [:],
            weight: 1,
            latencyMS: nil
        )
        let data = try SingBoxCompiler.compile(document: doc, node: node)
        let json = String(data: data, encoding: .utf8)!
        XCTAssertTrue(json.contains("socks"))
        XCTAssertFalse(json.contains("a.test"))
        XCTAssertTrue(json.contains("127.0.0.1"))
    }
}
