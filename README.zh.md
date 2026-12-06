# OpenAA

[English](README.md) | [Tiếng Việt](README.vi.md) | **中文**

**OpenAA** 是 Android Auto 手机端的替代方案。将它安装在 Android 手机上，通过 USB 或无线方式连接支持 Android Auto 的汽车或车机，即可在车载屏幕上使用手机中的常用应用。无需 Google Play 服务。

> **免责声明：** OpenAA 是独立项目，与 Google 无关联，未获得 Google 的认可，也不是 Google 的产品。Android Auto 是 Google LLC 的商标。

## 功能

- 🔌 **有线和无线**：通过 USB 连接，或通过蓝牙 + Wi-Fi 无线连接。
- 📱 **在车载屏幕上使用手机应用**：在车机屏幕上运行普通 Android 应用，并通过触摸进行操作。
- 🔊 **车载音频**：音乐、导航和通话通过汽车扬声器播放。
- 🎙️ **语音助手**：支持**普通话**语音指令，可以打开应用、播放音乐、导航或搜索 YouTube 视频（同时支持英语和越南语）。
- 🚫 **无需 Google Play 服务**：可在没有 Google 服务的手机上使用。
- 🌍 **支持 25 种以上语言**。

## 截图

使用 Android Auto Desktop Head Unit 截取。

### 主界面

![OpenAA 主界面，包含导航快捷方式和媒体控制](screenshots/dashboard.png)

### YouTube

![在车机上运行的 YouTube](screenshots/youtube.png)

### 应用列表

![OpenAA 应用列表](screenshots/app-launcher.png)

### 分屏

![YouTube 和 Chrome 并排显示](screenshots/split-screen.png)

## 系统要求

- 支持 **Android Auto** 的汽车或车机（原厂内置或兼容的适配器）。
- 运行 **Android 11 或更高版本**的 Android 手机（ARM64）。
  - 在 **Android 12 及更低版本**上，只有当手机屏幕保持亮起且未锁定时，手机应用才会显示在车载屏幕上。
- 已安装并运行 [Shizuku](https://shizuku.rikka.app/)，用于在车载屏幕上显示手机应用。
- 无线连接：手机和汽车都需要支持蓝牙和 Wi-Fi。

## 安装

1. 从 [Releases](../../releases) 下载最新的 `.apk` 文件。
2. 在手机上打开该文件，如有提示，请允许安装未知来源的应用。
3. 打开 OpenAA，按照设置向导授予所需权限。

## 使用方法

### USB 连接

1. 使用数据线将手机连接到汽车的 Android Auto USB 接口。
2. 当 Android 询问使用哪个应用打开时，选择 **OpenAA**。
3. 如果打开的是其他应用，请在 Android 设置中清除该应用的"默认打开"设置，然后重新连接。

### 无线连接

1. 打开蓝牙和 Wi-Fi，并在蓝牙设置中将手机与汽车配对。
2. 允许"附近的设备"/"位置信息"权限（Android 17 还需要**本地网络**权限）。
3. 在 OpenAA 中打开无线连接页面，选择你的汽车，并接受加入汽车 Wi-Fi 的请求。

### 在车载屏幕上使用手机应用

1. 安装并启动 [Shizuku](https://shizuku.rikka.app/)，然后在 Shizuku 中授权 OpenAA。
2. 在 OpenAA 中选择要显示在车载屏幕上的应用。
3. 连接后，在车载屏幕的应用列表中点击应用即可打开。

### 语音助手

目前语音助手支持**普通话**。将 OpenAA 界面语言设为中文时，助手会使用普通话识别和回复（繁体中文或其他中文地区设置同样使用普通话）。

点击车载屏幕上的麦克风并说出指令，例如：

- "打开谷歌地图"
- "播放周杰伦的歌"
- "找附近的加油站"
- "现在几点了"

搜索视频需要网络连接。

## 提示

- 在部分手机（小米、OPPO、vivo、华为等）上，请为 OpenAA 允许**自启动**并关闭**电池优化**，以便在后台保持连接。
- 如果车载屏幕一直黑屏，请拔下数据线，关闭 OpenAA 后重试。
- 部分应用的车载音频可能需要 Shizuku 或屏幕共享权限。
- 如果通过 USB 连接汽车后 Shizuku 断开，请进入**开发者选项 → 默认 USB 配置**，选择**不传输数据**（仅充电），然后重新启动 Shizuku。
