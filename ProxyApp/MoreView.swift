import SwiftUI

struct MoreView: View {
    @EnvironmentObject private var model: AppModel

    var body: some View {
        NavigationStack {
            Form {
                Section("订阅") {
                    TextField("订阅地址", text: $model.subscriptionURL)
                        .textInputAutocapitalization(.never)
                        .keyboardType(.URL)
                    Button("更新订阅") {
                        Task { await model.saveSubscription() }
                    }
                }
                Section("脚本") {
                    Button("运行示例脚本") {
                        Task { await model.runSampleScript() }
                    }
                    if !model.scriptLog.isEmpty {
                        Text(model.scriptLog)
                    }
                }
                Section("日志") {
                    Text(model.runtime.lastError ?? "暂无错误")
                    Text(model.lastMessage.isEmpty ? "暂无消息" : model.lastMessage)
                }
                Section("关于") {
                    Text("ProxyApp 原创客户端")
                    Text("URL 重写第一版只保存，不执行。")
                }
            }
            .navigationTitle("更多")
        }
    }
}
