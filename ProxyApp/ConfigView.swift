import SwiftUI

struct ConfigView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        NavigationStack {
            VStack {
                TextEditor(text: $model.configText)
                    .font(.system(.body, design: .monospaced))
                    .padding(8)
                if !model.lastMessage.isEmpty {
                    Text(model.lastMessage)
                        .font(.footnote)
                        .foregroundStyle(.secondary)
                }
            }
            .navigationTitle("配置")
            .toolbar {
                Button("保存") { model.saveConfig() }
            }
        }
    }
}
