## 编译前置配置说明

### 项目文件（.pro）配置

本模块依赖 Qt 的网络（Network）和图表（Charts）组件。在使用本模块前，请确保项目的 .pro 文件中已包含相应的模块支持。
    
    QT += network charts

### 对外核心函数接口 (API)

在实例化 AI_part 对象后，外部模块可以直接调用以下公开接口，或通过 Qt 信号与槽机制进行数据联动：

1. 密钥安全管理接口

本模块不支持硬编码明文密钥。系统引入了基于 QSettings 的配置管理器，用户输入的密钥将在本地自动进行 Base64 混淆加密长期存储，支持跨生命周期自动读取。

保存用户输入的密钥：
    
    void saveApiKey(const QString &userInputKey)
    
用途：接收外部输入的密钥明文，对其进行 Base64 加密后写入系统注册表或本地配置文件。

读取本地已存的密钥：

    QString loadApiKey()

返回值：返回当前本地解密后的可用密钥字符串。若返回空字符串，说明本地未存储任何密钥，外部模块需引导用户输入初始密钥。

2. 数据联动公共槽函数 (Public Slots)

外部模块可通过 Qt 信号或直接引用的方式，将业务数据传入以下公共槽：

触发 AI 生成例句：

    void onUserKeywordInputReceived(const QString &word)

用途：传入指定的英语单词。内部会自动触发本地加密密钥的读取，并向云端大模型发起异步网络请求。

触发折线图重绘：

    void onUserHistoryDataReceived(const QList &data)

用途：传入历史正确率/错误率的数据点序列。

注意：QPointF(X, Y) 中，X 轴必须为代表进程或天数的整数，Y 轴代表百分比数值，范围必须严格控制在 0.0 至 100.0 之间。

3. 本地异步状态通知信号 (Signals)

由于大模型网络请求采用异步通信机制，外部模块需通过 connect 监听以下信号，以获取异步返回的数据并渲染 UI 控件：

AI 解析成功信号：
    
    void aiRequestFinished(const QString &example, const QString &translation, const QString &quiz, const QString &answer)

参数说明：

example: 本次请求生成的完整英文例句

translation: 例句对应的中文翻译，采用 UTF-8 编码

quiz: 关键单词被挖空后的练习句，默认使用三个下划线代替关键单词

answer: 挖空题的标准答案，即原单词

AI 请求失败信号：

    void aiRequestFailed(const QString &errorString)

参数说明：当遭遇网络故障、本地密钥缺失或服务器 API 返回异常时发射，返回具体的错误原因描述，便于外部模块调用弹窗警告。
