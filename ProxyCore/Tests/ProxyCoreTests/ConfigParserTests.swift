import XCTest
@testable import ProxyCore

final class ConfigParserTests: XCTestCase {
    func testParsesFourSectionsAndRejectsUnknownPolicy() throws {
        let text = """
        [Settings]
        bypass-system-proxy = true
        [Routing]
        DOMAIN-SUFFIX,example.com,DIRECT
        FINAL,PROXY
        [Hosts]
        localhost=127.0.0.1
        [Rewrites]
        ^http://a.test http://b.test 302
        """
        let doc = try ConfigParser.parse(text)
        XCTAssertEqual(doc.settings["bypass-system-proxy"], "true")
        XCTAssertEqual(doc.hosts["localhost"], "127.0.0.1")
        XCTAssertEqual(doc.rewrites.count, 1)
        XCTAssertEqual(doc.rewrites[0].statusCode, 302)
        XCTAssertEqual(doc.rules.count, 2)

        XCTAssertThrowsError(try ConfigParser.parse("[Settings]\n[Routing]\nDOMAIN,a.com,BLOCK\n[Hosts]\n[Rewrites]\n")) { error in
            let configError = error as? ConfigError
            XCTAssertEqual(configError?.line, 3)
        }
    }

    func testRejectsGeoIPWithoutCountryCode() {
        XCTAssertThrowsError(try ConfigParser.parse("[Settings]\n[Routing]\nGEOIP,DIRECT\n[Hosts]\n[Rewrites]\n"))
    }
}
