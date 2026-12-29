import Foundation

public enum RuleMatcher {
    public static func decide(host: String, port: Int, ip: String?, rules: [RoutingRule]) -> RoutePolicy {
        for rule in rules {
            if matches(rule, host: host, port: port, ip: ip) {
                return rule.policy
            }
        }
        return .proxy
    }

    private static func matches(_ rule: RoutingRule, host: String, port: Int, ip: String?) -> Bool {
        switch rule.kind {
        case .domainSuffix:
            return host == rule.argument || host.hasSuffix("." + rule.argument)
        case .domain:
            return host == rule.argument
        case .domainKeyword:
            return host.contains(rule.argument)
        case .ipCIDR:
            guard let ip else { return false }
            return ipv4(ip, inCIDR: rule.argument)
        case .geoIP:
            return false
        case .final:
            return true
        case .destPort:
            return String(port) == rule.argument
        case .and:
            return rule.children.allSatisfy { matches($0, host: host, port: port, ip: ip) }
        case .or:
            return rule.children.contains { matches($0, host: host, port: port, ip: ip) }
        }
    }

    private static func ipv4(_ ip: String, inCIDR cidr: String) -> Bool {
        let parts = cidr.split(separator: "/")
        guard parts.count == 2, let prefix = Int(parts[1]), prefix >= 0, prefix <= 32 else { return false }
        guard let address = ipv4Value(ip), let network = ipv4Value(String(parts[0])) else { return false }
        if prefix == 0 { return true }
        let mask = prefix == 32 ? UInt32.max : ~UInt32(0) << (32 - prefix)
        return (address & mask) == (network & mask)
    }

    private static func ipv4Value(_ text: String) -> UInt32? {
        let octets = text.split(separator: ".").compactMap { UInt32($0) }
        guard octets.count == 4, octets.allSatisfy({ $0 <= 255 }) else { return nil }
        return (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3]
    }
}
