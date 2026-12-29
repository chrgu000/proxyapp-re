import XCTest
@testable import ProxyCore

final class RuleMatcherTests: XCTestCase {
    func testFirstMatchAndLogicalAnd() throws {
        let rules = try ConfigParser.parse("""
        [Settings]
        [Routing]
        AND,((DOMAIN,blocked.test),(DEST-PORT,443)),REJECT
        DOMAIN-SUFFIX,example.com,DIRECT
        FINAL,PROXY
        [Hosts]
        [Rewrites]
        """).rules
        XCTAssertEqual(RuleMatcher.decide(host: "blocked.test", port: 443, ip: nil, rules: rules), .reject)
        XCTAssertEqual(RuleMatcher.decide(host: "www.example.com", port: 80, ip: nil, rules: rules), .direct)
        XCTAssertEqual(RuleMatcher.decide(host: "other.test", port: 80, ip: nil, rules: rules), .proxy)
    }

    func testMissingFinalDefaultsToProxy() throws {
        let rules = try ConfigParser.parse("""
        [Settings]
        [Routing]
        DOMAIN,only.test,DIRECT
        [Hosts]
        [Rewrites]
        """).rules
        XCTAssertEqual(RuleMatcher.decide(host: "other.test", port: 80, ip: nil, rules: rules), .proxy)
    }
}
