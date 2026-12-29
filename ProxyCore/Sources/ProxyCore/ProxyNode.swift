import Foundation

public enum NodeKind: String, Codable, Equatable, Sendable, CaseIterable {
    case http
    case socks5
    case shadowsocks
    case vmess
    case trojan
    case vless
    case hysteria2
}

public struct ProxyNode: Codable, Equatable, Identifiable, Sendable {
    public var id: String
    public var name: String
    public var kind: NodeKind
    public var host: String
    public var port: Int
    public var fields: [String: String]
    public var weight: Int
    public var latencyMS: Int?

    public init(
        id: String,
        name: String,
        kind: NodeKind,
        host: String,
        port: Int,
        fields: [String: String],
        weight: Int,
        latencyMS: Int?
    ) {
        self.id = id
        self.name = name
        self.kind = kind
        self.host = host
        self.port = port
        self.fields = fields
        self.weight = weight
        self.latencyMS = latencyMS
    }
}

public struct NodeCatalog: Codable, Equatable, Sendable {
    public var nodes: [ProxyNode]
    public var selectedID: String?

    public init(nodes: [ProxyNode] = [], selectedID: String? = nil) {
        self.nodes = nodes
        self.selectedID = selectedID
    }

    public var selected: ProxyNode? {
        nodes.first { $0.id == selectedID } ?? nodes.first
    }
}
