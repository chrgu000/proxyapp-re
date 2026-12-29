import Foundation

public enum ConfigParser {
    public static func parse(_ text: String) throws -> ConfigDocument {
        var section = ""
        var settings: [String: String] = [:]
        var rules: [RoutingRule] = []
        var hosts: [String: String] = [:]
        var rewrites: [RewriteRule] = []
        var seen: Set<String> = []

        let lines = text.split(separator: "\n", omittingEmptySubsequences: false)
        for (index, rawLine) in lines.enumerated() {
            let lineNumber = index + 1
            let line = rawLine.trimmingCharacters(in: .whitespaces)
            if line.isEmpty || line.hasPrefix("#") || line.hasPrefix(";") {
                continue
            }
            if line.hasPrefix("[") && line.hasSuffix("]") {
                section = String(line.dropFirst().dropLast())
                seen.insert(section)
                continue
            }
            switch section {
            case "Settings":
                let parts = line.split(separator: "=", maxSplits: 1).map { $0.trimmingCharacters(in: .whitespaces) }
                guard parts.count == 2, !parts[0].isEmpty else {
                    throw ConfigError(line: lineNumber, message: "设置行格式无效")
                }
                settings[parts[0]] = parts[1]
            case "Routing":
                rules.append(try parseRule(line, line: lineNumber, inheritedPolicy: nil))
            case "Hosts":
                let parts = line.split(separator: "=", maxSplits: 1).map { $0.trimmingCharacters(in: .whitespaces) }
                guard parts.count == 2, !parts[0].isEmpty, !parts[1].isEmpty else {
                    throw ConfigError(line: lineNumber, message: "主机映射格式无效")
                }
                hosts[parts[0]] = parts[1]
            case "Rewrites":
                rewrites.append(try parseRewrite(line, line: lineNumber))
            default:
                throw ConfigError(line: lineNumber, message: "内容出现在未知分段中")
            }
        }

        for required in ["Settings", "Routing", "Hosts", "Rewrites"] where !seen.contains(required) {
            throw ConfigError(line: 1, message: "缺少分段 [\(required)]")
        }

        return ConfigDocument(
            settings: settings,
            rules: rules,
            hosts: hosts,
            rewrites: rewrites,
            rawText: text
        )
    }

    private static func parseRule(_ line: String, line lineNumber: Int, inheritedPolicy: RoutePolicy?) throws -> RoutingRule {
        if line.hasPrefix("AND,") || line.hasPrefix("OR,") {
            return try parseLogical(line, line: lineNumber)
        }

        let parts = splitCSV(line)
        guard parts.count >= 2 else {
            throw ConfigError(line: lineNumber, message: "规则字段不足")
        }
        guard let kind = RuleKind(rawValue: parts[0]) else {
            throw ConfigError(line: lineNumber, message: "未知规则类型")
        }

        let policyToken: String
        let argument: String
        var noResolve = false
        if kind == .final {
            argument = ""
            policyToken = parts[1]
            if parts.count > 2, parts[2] == "no-resolve" { noResolve = true }
        } else {
            guard parts.count >= 3 else {
                throw ConfigError(line: lineNumber, message: "规则缺少策略")
            }
            argument = parts[1]
            policyToken = parts[2]
            if parts.count > 3, parts[3] == "no-resolve" { noResolve = true }
        }

        guard let policy = RoutePolicy(rawValue: policyToken) ?? inheritedPolicy else {
            throw ConfigError(line: lineNumber, message: "未知策略")
        }
        if RoutePolicy(rawValue: policyToken) == nil && inheritedPolicy == nil {
            throw ConfigError(line: lineNumber, message: "未知策略")
        }
        if kind != .final && RoutePolicy(rawValue: policyToken) == nil {
            throw ConfigError(line: lineNumber, message: "未知策略")
        }

        if kind == .geoIP {
            let code = argument.uppercased()
            guard code.count == 2, code.unicodeScalars.allSatisfy({ CharacterSet.letters.contains($0) }) else {
                throw ConfigError(line: lineNumber, message: "GEOIP 需要两个字母的国家代码")
            }
        }

        return RoutingRule(
            kind: kind,
            argument: argument,
            policy: RoutePolicy(rawValue: policyToken) ?? policy,
            noResolve: noResolve,
            line: lineNumber
        )
    }

    private static func parseLogical(_ line: String, line lineNumber: Int) throws -> RoutingRule {
        guard let firstComma = line.firstIndex(of: ",") else {
            throw ConfigError(line: lineNumber, message: "逻辑规则格式无效")
        }
        let kindToken = String(line[..<firstComma])
        guard let kind = RuleKind(rawValue: kindToken) else {
            throw ConfigError(line: lineNumber, message: "未知规则类型")
        }
        let rest = String(line[line.index(after: firstComma)...])
        guard rest.hasPrefix("(("), let close = rest.range(of: "))") else {
            throw ConfigError(line: lineNumber, message: "逻辑规则缺少条件")
        }
        let inner = String(rest[rest.index(rest.startIndex, offsetBy: 2)..<close.lowerBound])
        let after = String(rest[close.upperBound...]).trimmingCharacters(in: CharacterSet(charactersIn: ","))
        let policyParts = splitCSV(after)
        guard let policyToken = policyParts.first, let policy = RoutePolicy(rawValue: policyToken) else {
            throw ConfigError(line: lineNumber, message: "未知策略")
        }

        let childTexts = inner.components(separatedBy: "),(")
        let children = try childTexts.map { child -> RoutingRule in
            let parts = splitCSV(child)
            guard parts.count >= 2, let childKind = RuleKind(rawValue: parts[0]) else {
                throw ConfigError(line: lineNumber, message: "逻辑子条件无效")
            }
            return RoutingRule(
                kind: childKind,
                argument: parts[1],
                policy: policy,
                line: lineNumber
            )
        }

        return RoutingRule(
            kind: kind,
            argument: "",
            policy: policy,
            children: children,
            line: lineNumber
        )
    }

    private static func parseRewrite(_ line: String, line lineNumber: Int) throws -> RewriteRule {
        let parts = line.split(whereSeparator: { $0.isWhitespace }).map(String.init)
        guard parts.count >= 2 else {
            throw ConfigError(line: lineNumber, message: "重写规则格式无效")
        }
        let status = parts.count >= 3 ? Int(parts[2]) : nil
        if parts.count >= 3 && status == nil {
            throw ConfigError(line: lineNumber, message: "重写状态码无效")
        }
        return RewriteRule(pattern: parts[0], replacement: parts[1], statusCode: status, line: lineNumber)
    }

    private static func splitCSV(_ line: String) -> [String] {
        line.split(separator: ",", omittingEmptySubsequences: false).map {
            $0.trimmingCharacters(in: .whitespaces)
        }
    }
}
