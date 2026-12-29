import Foundation

public enum SingBoxCompiler {
    public static func compile(document: ConfigDocument, node: ProxyNode) throws -> Data {
        let dnsServer = document.settings["dns-server"] ?? "system"
        var dnsServers: [[String: Any]] = [
            ["tag": "dns-main", "address": dnsServer == "system" ? "local" : dnsServer]
        ]
        if let fallback = document.settings["fallback-dns-server"], fallback != "system" {
            dnsServers.append(["tag": "dns-fallback", "address": fallback])
        }

        var rules: [[String: Any]] = []
        for rule in document.rules {
            rules.append(contentsOf: compileRule(rule))
        }

        let ipv6 = (document.settings["ipv6"] ?? "true") != "false"
        let config: [String: Any] = [
            "log": ["level": "info"],
            "dns": [
                "servers": dnsServers,
                "strategy": ipv6 ? "prefer_ipv4" : "ipv4_only"
            ],
            "inbounds": [
                [
                    "type": "tun",
                    "tag": "tun-in",
                    "inet4_address": "172.19.0.1/30",
                    "auto_route": true,
                    "strict_route": false,
                    "stack": "system"
                ]
            ],
            "outbounds": [
                outbound(for: node),
                ["type": "direct", "tag": "direct"],
                ["type": "block", "tag": "block"]
            ],
            "route": [
                "rules": rules,
                "final": "proxy"
            ],
            "hosts": document.hosts
        ]

        return try JSONSerialization.data(withJSONObject: config, options: [.prettyPrinted, .sortedKeys])
    }

    private static func outbound(for node: ProxyNode) -> [String: Any] {
        var outbound: [String: Any] = [
            "tag": "proxy",
            "server": node.host,
            "server_port": node.port
        ]
        switch node.kind {
        case .http:
            outbound["type"] = "http"
        case .socks5:
            outbound["type"] = "socks"
        case .shadowsocks:
            outbound["type"] = "shadowsocks"
            outbound["method"] = node.fields["method"] ?? "aes-128-gcm"
            outbound["password"] = node.fields["password"] ?? ""
        case .vmess:
            outbound["type"] = "vmess"
            outbound["uuid"] = node.fields["uuid"] ?? ""
            outbound["security"] = "auto"
        case .trojan:
            outbound["type"] = "trojan"
            outbound["password"] = node.fields["password"] ?? ""
        case .vless:
            outbound["type"] = "vless"
            outbound["uuid"] = node.fields["uuid"] ?? ""
        case .hysteria2:
            outbound["type"] = "hysteria2"
            outbound["password"] = node.fields["password"] ?? ""
        }
        return outbound
    }

    private static func compileRule(_ rule: RoutingRule) -> [[String: Any]] {
        let outbound: String
        switch rule.policy {
        case .direct: outbound = "direct"
        case .proxy: outbound = "proxy"
        case .reject: outbound = "block"
        }

        switch rule.kind {
        case .domainSuffix:
            return [["domain_suffix": [rule.argument], "outbound": outbound]]
        case .domain:
            return [["domain": [rule.argument], "outbound": outbound]]
        case .domainKeyword:
            return [["domain_keyword": [rule.argument], "outbound": outbound]]
        case .ipCIDR:
            return [["ip_cidr": [rule.argument], "outbound": outbound]]
        case .geoIP:
            return [["geoip": [rule.argument.lowercased()], "outbound": outbound]]
        case .final:
            return [["outbound": outbound]]
        case .destPort:
            return [["port": [Int(rule.argument) ?? 0], "outbound": outbound]]
        case .and:
            var combined: [String: Any] = ["outbound": outbound]
            for child in rule.children {
                switch child.kind {
                case .domain: combined["domain"] = [child.argument]
                case .domainSuffix: combined["domain_suffix"] = [child.argument]
                case .domainKeyword: combined["domain_keyword"] = [child.argument]
                case .destPort: combined["port"] = [Int(child.argument) ?? 0]
                case .ipCIDR: combined["ip_cidr"] = [child.argument]
                default: break
                }
            }
            return [combined]
        case .or:
            return rule.children.flatMap { child in
                var copy = child
                copy.policy = rule.policy
                return compileRule(copy)
            }
        }
    }
}
