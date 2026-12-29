import Foundation

public enum SubscriptionKind: String, Equatable, Sendable {
    case config
    case nodes
}

public struct SubscriptionPayload: Equatable, Sendable {
    public var kind: SubscriptionKind
    public var document: ConfigDocument?
    public var nodes: [ProxyNode]

    public init(kind: SubscriptionKind, document: ConfigDocument?, nodes: [ProxyNode]) {
        self.kind = kind
        self.document = document
        self.nodes = nodes
    }
}

public enum SubscriptionValidator {
    public static func validate(_ text: String) throws -> SubscriptionPayload {
        let trimmed = text.trimmingCharacters(in: .whitespacesAndNewlines)
        if trimmed.contains("[Settings]") || trimmed.contains("[Routing]") {
            let document = try ConfigParser.parse(trimmed)
            return SubscriptionPayload(kind: .config, document: document, nodes: [])
        }

        let lines = trimmed.split(whereSeparator: \.isNewline).map { $0.trimmingCharacters(in: .whitespaces) }.filter { !$0.isEmpty }
        guard !lines.isEmpty else { throw SubscriptionError.invalid }
        let nodes = try lines.map { try ShareLinkParser.parse($0) }
        return SubscriptionPayload(kind: .nodes, document: nil, nodes: nodes)
    }
}

public enum SubscriptionError: Error, Equatable {
    case invalid
}
