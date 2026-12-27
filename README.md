# Syncthing for Magisk

<a name="project-top"></a>

<p align="center"><img src=".github/readme-banner.svg" width="100%" alt="Android / Magisk — Sync from the first boot"></p>

<p align="center"><a href="README_EN.md">English</a> · <strong>简体中文</strong></p>

<p align="center"><a href="#guide-3">下载</a> &nbsp; · &nbsp; <a href="#guide-4">如何安装</a> &nbsp; · &nbsp; <a href="#guide-2">特性</a></p>

## 简介

这是一个 Magisk 模块，它允许 Syncthing 在你的安卓设备上作为一个系统服务在后台持续运行。开机后，Syncthing 将自动启动，无需手动打开任何应用。

<a name="guide-2"></a>

## 特性

- **开机自启**: 设备启动后，Syncthing 服务会自动在后台运行。
- **崩溃自动拉起**: 内置监督循环，进程意外退出后会自动重启（通过 Action 按钮停止的除外）。
- **内核更新**：默认构建从 Syncthing 正式版中选取最新版。服务以 `--no-upgrade` 启动，已安装的设备需要更新模块并重启才能切换内核。
- **多架构支持**: 一个 zip 内含 arm64-v8a、armeabi-v7a、x86_64、x86 四种二进制，安装时按设备实际 ABI 自动选用，不支持的架构会中止安装。
- **独立身份**: 首次启动时自动为你的设备生成唯一的设备 ID、证书和 API key，模块内不预置任何配置。
- **Action 开关**: 在 Magisk Manager 中点按 Action 按钮即可停止/启动 Syncthing。停止时只处理本模块的进程，最多等待 10 秒后强制结束。重新启动时按钮清除停止标记，由常驻的监督进程在下一轮检查时拉起（轮询间隔 5 秒）。
- **日志记录**: 运行日志被保存在数据目录中（每次 `service.sh` 启动时若超过 1 MiB，仅保留最后 256 KiB），方便排查问题。

<a name="guide-3"></a>

## 下载

- **测试版（pre-release）**: 每次推送/合并到 `main` 分支，GitHub Actions 会自动构建并发布为 pre-release，可在 [Releases](https://github.com/100pangci/Syncthing-for-magisk/releases) 页面获取，标签格式为 `vx.y.z.0-pre.构建号`。
- **正式版**：推送标签时，[构建工作流](.github/workflows/build.yml) 会按原标签查找 Syncthing 的上游 Release。以 `v2.1.3` 为例，构建成功后该标签下会附上 `Syncthing-for-Magisk-v2.1.3.0.zip` 和 `.sha256`。直接推送四段模块版本而上游没有对应标签时，构建会失败。
- **手动构建**: 在 [Actions](https://github.com/100pangci/Syncthing-for-magisk/actions) 页面手动触发，可指定 Syncthing 版本（如 `v2.1.3`）；留空则使用最新正式版。手动指定时允许选择上游预发布版。在 `main` 上触发会发布 pre-release，其他普通分支仅上传 Actions 构件。

模块版本号固定为四段：前三段跟随所打包的 Syncthing 内核版本，第四位是模块自身的修订号（例如内核 v2.1.3 → 模块 v2.1.3.0）。zip 内的模块版本号会自动同步为实际打包的内核版本。从旧版本（Syncthing v1.x）升级时，Syncthing v2 会自动迁移配置和数据库，首次启动可能需要重新扫描一遍同步文件夹。

<a name="guide-4"></a>

## 如何安装

1.  下载发布附件中的 `Syncthing-for-Magisk-v<version>.zip`。GitHub 自动生成的源码压缩包缺少构建时加入的二进制文件，无法安装。
2.  打开 Magisk Manager。
3.  进入 `模块` -> `从本地安装`。
4.  选择你下载的 `zip` 文件。
5.  安装完成后，重启你的设备。

升级前请备份配置目录。如果新目录还没有 `config.xml`，[安装脚本](customize.sh) 将依次检查 `/data/adb/modules/syncthing-for-magisk/config` 和 `/data/adb/syncthing-for-magisk/config`，从第一个含有 `config.xml` 的目录复制数据。

## 如何配置和使用

### 访问 Syncthing Web UI

[开机脚本](service.sh) 会等待系统完成启动（最长 180 秒），再等 15 秒后继续。首次启动还要生成配置。Syncthing 启动后，你可以在手机上的浏览器中打开 `http://127.0.0.1:8384` 来访问其 Web 管理界面。

**首次使用后请立即在 WebUI 中设置 GUI 用户名和密码**（操作 -> 设置 -> GUI），否则设备上拥有网络权限的任何应用都可能通过 localhost 访问管理界面。

同步的文件夹需要在 WebUI 中手动添加（例如 `/storage/emulated/0/Sync`）。

### 重要文件路径

- **数据目录**: Syncthing 的所有配置（包括密钥和文件夹设置）都保存在这里。该目录位于模块目录之外，因此**模块更新不会丢失配置**。
  `/data/local/syncthing-for-magisk/config`

- **日志文件**: 如果 Syncthing 无法启动或运行异常，请检查这个文件。
  `/data/local/syncthing-for-magisk/config/syncthing.log`

- **Syncthing 主程序**:
  `/data/adb/modules/syncthing-for-magisk/bin/syncthing`

- **停止标记**: 通过 Action 按钮停止后，服务监督循环会因为这个标记文件而暂停；重启设备后自动清除。
  `/data/local/syncthing-for-magisk/syncthing.stop`

### 权限说明

服务通过模块自带的 `run-as-shell` 切换到 Android 的 `shell` 用户，并在生成配置和启动 Syncthing 前核对 UID/GID 均为 `2000`。如果工具缺失或降权失败，服务会停止启动，错误原因写入 `syncthing.log`。

### DNS 说明

许多 Android 设备上不存在 `/etc/resolv.conf`，这会导致静态编译的 Go 程序（包括 Syncthing）无法解析域名。Syncthing 是纯 Go 静态二进制，解析器**硬编码读取 `/etc/resolv.conf`，没有提供自定义 DNS 服务器的启动参数**（已核对官方源码，serve 的启动选项里没有任何 DNS 相关开关）。因此模块只能通过 Magisk 无损挂载一份 `resolv.conf`（8.8.8.8 / 1.1.1.1）到 `/system/etc` 来解决。

请注意：这份文件主要影响读取它的静态 Go 程序，Android 系统自身的解析流程走 netd/bionic，不受影响；但 Syncthing 的域名解析不会跟随系统配置的私有 DNS/VPN，若所在网络封锁了这两个公共 DNS，可能需要自行修改模块内的 `resolv.conf`。

---

<p align="center"><a href="https://github.com/100pangci">100pangci</a> &nbsp; · &nbsp; <a href="#project-top">↑ Syncthing-for-magisk</a></p>
