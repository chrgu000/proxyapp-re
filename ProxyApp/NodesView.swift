import ProxyCore
import SwiftUI

struct NodesView: View {
    @EnvironmentObject private var model: AppModel
    @State private var name = ""
    @State private var host = ""
    @State private var port = "1080"
    @State private var kind: NodeKind = .socks5
    @State private var link = ""

    var body: some View {
        NavigationStack {
            List {
                Section("添加节点") {
                    TextField("名称", text: $name)
                    TextField("主机", text: $host)
                    TextField("端口", text: $port)
                        .keyboardType(.numberPad)
                    Picker("协议", selection: $kind) {
                        ForEach(NodeKind.allCases, id: \.self) { item in
                            Text(item.rawValue).tag(item)
                        }
                    }
                    Button("保存节点") {
                        model.addManualNode(name: name, kind: kind, host: host, port: Int(port) ?? 0)
                    }
                    .disabled(host.isEmpty || Int(port) == nil)
                }
                Section("导入分享链接") {
                    TextField("链接", text: $link)
                    Button("导入") { model.importLink(link) }
                        .disabled(link.isEmpty)
                }
                Section("节点列表") {
                    ForEach(model.catalog.nodes) { node in
                        Button {
                            model.select(node)
                        } label: {
                            HStack {
                                VStack(alignment: .leading) {
                                    Text(node.name)
                                    Text("\(node.kind.rawValue) \(node.host):\(node.port)")
                                        .font(.caption)
                                        .foregroundStyle(.secondary)
                                }
                                Spacer()
                                if model.catalog.selectedID == node.id {
                                    Image(systemName: "checkmark")
                                }
                                if let latency = node.latencyMS {
                                    Text("\(latency) ms")
                                        .font(.caption)
                                }
                            }
                        }
                    }
                    .onDelete(perform: model.deleteNodes)
                }
            }
            .navigationTitle("节点")
            .toolbar {
                ToolbarItemGroup(placement: .navigationBarTrailing) {
                    Button("测速") { Task { await model.pingAll() } }
                    Button("延迟") { model.sortByLatency() }
                    Button("权重") { model.sortByWeight() }
                }
            }
        }
    }
}
