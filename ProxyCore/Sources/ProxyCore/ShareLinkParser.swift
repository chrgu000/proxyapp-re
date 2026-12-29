import Foundation

public enum ShareLinkParser {
    public static func parse(_ raw: String) throws -> ProxyNode {
        let trimmed = raw.trimmingCharacters(in: .whitespacesAndNewlines)
        guard let url = URL(string: trimmed), let scheme = url.scheme?.lowercased() else {
            throw ShareLinkError.invalid
        }

        let name = url.fragment?.removingPercentEncoding ?? url.host ?? scheme
        switch scheme {
        case "http":
            return try hostPortNode(url, kind: .http, name: name, fields: userFields(url, userKey: "username", passwordKey: "password"))
        case "socks", "socks5":
            return try hostPortNode(url, kind: .socks5, name: name, fields: userFields(url, userKey: "username", passwordKey: "password"))
        case "ss":
            return try parseShadowsocks(trimmed, name: name)
        case "vmess":
            return try parseVMess(trimmed, fallbackName: name)
        case "trojan":
            return try hostPortNode(url, kind: .trojan, name: name, fields: ["password": url.user ?? ""])
        case "vless":
            var fields = queryFields(url)
            fields["uuid"] = url.user ?? ""
            return try hostPortNode(url, kind: .vless, name: name, fields: fields)
        case "hysteria2", "hy2":
            var fields = queryFields(url)
            fields["password"] = url.user ?? url.password ?? ""
            return try hostPortNode(url, kind: .hysteria2, name: name, fields: fields)
        default:
            throw ShareLinkError.unsupported
        }
    }

    private static func hostPortNode(_ url: URL, kind: NodeKind, name: String, fields: [String: String]) throws -> ProxyNode {
        guard let host = url.host, let port = url.port else { throw ShareLinkError.invalid }
        return ProxyNode(
            id: UUID().uuidString,
            name: name,
            kind: kind,
            host: host,
            port: port,
            fields: fields,
            weight: 1,
            latencyMS: nil
        )
    }

    private static func userFields(_ url: URL, userKey: String, passwordKey: String) -> [String: String] {
        var fields: [String: String] = [:]
        if let user = url.user { fields[userKey] = user }
        if let password = url.password { fields[passwordKey] = password }
        return fields
    }

    private static func queryFields(_ url: URL) -> [String: String] {
        var fields: [String: String] = [:]
        URLComponents(url: url, resolvingAgainstBaseURL: false)?.queryItems?.forEach { item in
            if let value = item.value { fields[item.name] = value }
        }
        return fields
    }

    private static func parseShadowsocks(_ raw: String, name: String) throws -> ProxyNode {
        if let url = URL(string: raw), let host = url.host, let port = url.port, let user = url.user {
            let decodedUser = user.removingPercentEncoding ?? user
            let methodPassword: String
            if let password = url.password {
                methodPassword = "\(decodedUser):\(password.removingPercentEncoding ?? password)"
            } else if decodedUser.contains(":") {
                methodPassword = decodedUser
            } else if let decoded = decodeBase64(decodedUser) {
                methodPassword = decoded
            } else {
                throw ShareLinkError.invalid
            }
            let parts = methodPassword.split(separator: ":", maxSplits: 1).map(String.init)
            guard parts.count == 2 else { throw ShareLinkError.invalid }
            return ProxyNode(
                id: UUID().uuidString,
                name: name,
                kind: .shadowsocks,
                host: host,
                port: port,
                fields: ["method": parts[0], "password": parts[1]],
                weight: 1,
                latencyMS: nil
            )
        }
        throw ShareLinkError.invalid
    }

    private static func parseVMess(_ raw: String, fallbackName: String) throws -> ProxyNode {
        let payload = String(raw.dropFirst("vmess://".count))
        guard let json = decodeBase64(payload),
              let data = json.data(using: .utf8),
              let object = try JSONSerialization.jsonObject(with: data) as? [String: Any],
              let host = object["add"] as? String,
              let portValue = object["port"]
        else {
            throw ShareLinkError.invalid
        }
        let port = Int("\(portValue)") ?? 0
        guard port > 0 else { throw ShareLinkError.invalid }
        let name = (object["ps"] as? String).flatMap { $0.isEmpty ? nil : $0 } ?? fallbackName
        var fields: [String: String] = [:]
        if let uuid = object["id"] as? String { fields["uuid"] = uuid }
        if let aid = object["aid"] { fields["alterId"] = "\(aid)" }
        if let net = object["net"] as? String { fields["network"] = net }
        return ProxyNode(
            id: UUID().uuidString,
            name: name,
            kind: .vmess,
            host: host,
            port: port,
            fields: fields,
            weight: 1,
            latencyMS: nil
        )
    }

    private static func decodeBase64(_ text: String) -> String? {
        var value = text.replacingOccurrences(of: "-", with: "+").replacingOccurrences(of: "_", with: "/")
        let pad = (4 - value.count % 4) % 4
        value += String(repeating: "=", count: pad)
        guard let data = Data(base64Encoded: value) else { return nil }
        return String(data: data, encoding: .utf8)
    }
}

public enum ShareLinkError: Error, Equatable {
    case invalid
    case unsupported
}
