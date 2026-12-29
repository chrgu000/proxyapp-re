import Foundation

public enum RoutePolicy: String, Equatable, Sendable {
    case direct = "DIRECT"
    case proxy = "PROXY"
    case reject = "REJECT"
}

public enum RuleKind: String, Equatable, Sendable {
    case domainSuffix = "DOMAIN-SUFFIX"
    case domain = "DOMAIN"
    case domainKeyword = "DOMAIN-KEYWORD"
    case ipCIDR = "IP-CIDR"
    case geoIP = "GEOIP"
    case final = "FINAL"
    case destPort = "DEST-PORT"
    case and = "AND"
    case or = "OR"
}

public struct RoutingRule: Equatable, Sendable {
    public var kind: RuleKind
    public var argument: String
    public var policy: RoutePolicy
    public var noResolve: Bool
    public var children: [RoutingRule]
    public var line: Int

    public init(
        kind: RuleKind,
        argument: String,
        policy: RoutePolicy,
        noResolve: Bool = false,
        children: [RoutingRule] = [],
        line: Int
    ) {
        self.kind = kind
        self.argument = argument
        self.policy = policy
        self.noResolve = noResolve
        self.children = children
        self.line = line
    }
}

public struct RewriteRule: Equatable, Sendable {
    public var pattern: String
    public var replacement: String
    public var statusCode: Int?
    public var line: Int

    public init(pattern: String, replacement: String, statusCode: Int?, line: Int) {
        self.pattern = pattern
        self.replacement = replacement
        self.statusCode = statusCode
        self.line = line
    }
}

public struct ConfigDocument: Equatable, Sendable {
    public var settings: [String: String]
    public var rules: [RoutingRule]
    public var hosts: [String: String]
    public var rewrites: [RewriteRule]
    public var rawText: String

    public init(
        settings: [String: String],
        rules: [RoutingRule],
        hosts: [String: String],
        rewrites: [RewriteRule],
        rawText: String
    ) {
        self.settings = settings
        self.rules = rules
        self.hosts = hosts
        self.rewrites = rewrites
        self.rawText = rawText
    }
}

public struct ConfigError: Error, Equatable, Sendable {
    public var line: Int
    public var message: String

    public init(line: Int, message: String) {
        self.line = line
        self.message = message
    }
}
