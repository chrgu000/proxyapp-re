import SwiftUI

struct ConnectView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        NavigationStack {
            VStack(spacing: 20) {
                Text(model.runtime.connected ? "已连接" : "未连接")
                    .font(.largeTitle.bold())
                Text(model.catalog.selected?.name ?? "未选择节点")
                    .foregroundStyle(.secondary)
                Text("配置：current.conf")
                    .foregroundStyle(.secondary)
                if let error = model.runtime.lastError ?? (model.lastMessage.isEmpty ? nil : model.lastMessage) {
                    Text(error)
                        .foregroundStyle(.red)
                        .multilineTextAlignment(.center)
                }
                Button(model.connecting ? "处理中…" : (model.runtime.connected ? "断开" : "连接")) {
                    Task { await model.toggleConnection() }
                }
                .buttonStyle(.borderedProminent)
                .disabled(model.connecting)
                Spacer()
            }
            .padding()
            .navigationTitle("连接")
        }
    }
}
