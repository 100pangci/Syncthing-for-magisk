# Syncthing for Magisk

<a name="project-top"></a>

<p align="center"><img src=".github/readme-banner.svg" width="100%" alt="Android / Magisk — Sync from the first boot"></p>

<p align="center"><strong>English</strong> · <a href="README.md">简体中文</a></p>

<p align="center"><a href="#guide-3">Downloads</a> &nbsp; · &nbsp; <a href="#guide-4">Installation</a> &nbsp; · &nbsp; <a href="#guide-2">Features</a></p>

## Introduction

This is a Magisk module that allows Syncthing to run continuously as a service in the background on your Android device. After booting, Syncthing will start automatically, with no need to manually open any app.

<a name="guide-2"></a>

## Features

- **Autostart on Boot**: The Syncthing service starts automatically after your device boots up.
- **Crash Recovery**: A supervisor loop restarts Syncthing automatically if it exits unexpectedly (unless you stopped it via the Action button).
- **Syncthing updates**: Builds default to the latest stable Syncthing release. The service runs with `--no-upgrade`. Update the module and reboot to use a new version.
- **Multi-architecture**: One zip carries binaries for arm64-v8a, armeabi-v7a, x86_64 and x86; the installer picks the binary matching the device ABI and aborts on unsupported architectures.
- **Unique Identity**: On first start, a unique device ID, certificates and API key are generated for your installation. No configuration is shipped inside the module.
- **Action Button**: Stop/start Syncthing by tapping the Action button in the Magisk Manager. The stop action targets only this module’s processes and gives them up to 10 seconds to exit before forcing termination. Starting clears the stop flag. The running supervisor checks it every 5 seconds.
- **Logging**: Runtime logs are saved in the data directory (when `service.sh` starts, it keeps the last 256 KiB if the log exceeds 1 MiB) for easy troubleshooting.

<a name="guide-3"></a>

## Downloads

- **Test builds (pre-releases)**: Every push/merge to the `main` branch is automatically built and published as a pre-release on the [Releases](https://github.com/100pangci/Syncthing-for-magisk/releases) page, tagged `vx.y.z.0-pre.<build number>`.
- **Stable releases**: For a tag push, the [build workflow](.github/workflows/build.yml) looks up the exact same tag in the upstream Syncthing releases. A successful build for `v2.1.3` attaches `Syncthing-for-Magisk-v2.1.3.0.zip` and its `.sha256` file to that tag. A four-part module tag with no matching upstream release will fail the build.
- **Manual builds**: Trigger manually from the [Actions](https://github.com/100pangci/Syncthing-for-magisk/actions) page, optionally pinning a Syncthing version (e.g. `v2.1.3`); leave empty for the latest stable release. An explicit version can select an upstream pre-release. Runs on `main` publish pre-releases. Other branches only upload Actions artifacts.

The module version always has four components: the first three follow the packaged Syncthing kernel, the fourth is the module's own build number (e.g. kernel v2.1.3 -> module v2.1.3.0). The version inside the zip is automatically synced to the packaged kernel. When upgrading from older builds (Syncthing v1.x), Syncthing v2 migrates the configuration and database automatically; the first start may rescan sync folders once.

<a name="guide-4"></a>

## Installation

1.  Download the `Syncthing-for-Magisk-v<version>.zip` release asset. GitHub’s source archive lacks the binaries added during the build.
2.  Open the Magisk app.
3.  Go to `Modules` -> `Install from storage`.
4.  Select the `zip` file you downloaded.
5.  Reboot your device once the installation is complete.

Back up your configuration before upgrading. If the new directory has no `config.xml`, the [installer](customize.sh) checks `/data/adb/modules/syncthing-for-magisk/config` followed by `/data/adb/syncthing-for-magisk/config`. It copies data from the first directory containing `config.xml`.

## Configuration and Usage

### Accessing the Syncthing Web UI

The [boot script](service.sh) waits up to 180 seconds for Android to finish booting, then waits another 15 seconds. The first start also generates a configuration. Once Syncthing is running, you can access its web management interface by opening `http://127.0.0.1:8384` in a browser on your phone.

**Right after first start, set a GUI username and password** (Actions -> Settings -> GUI), otherwise any app on the device with network access may reach the admin interface via localhost.

Sync folders need to be added manually in the Web UI (e.g. `/storage/emulated/0/Sync`).

### Key File Paths

- **Data Directory**: All of Syncthing's configuration (including keys and folder settings) is stored here. This directory lives outside the module directory, so **module updates will not wipe your configuration**.
    `/data/local/syncthing-for-magisk/config`

- **Log File**: If Syncthing fails to start or behaves unexpectedly, check this file.
    `/data/local/syncthing-for-magisk/config/syncthing.log`

- **Syncthing Executable**:
    `/data/adb/modules/syncthing-for-magisk/bin/syncthing`

- **Stop Flag**: After stopping via the Action button, the supervisor loop pauses because of this file; it is cleared automatically on reboot.
    `/data/local/syncthing-for-magisk/syncthing.stop`

### Privileges

The service uses its bundled `run-as-shell` launcher to switch to Android's `shell` user. It verifies UID and GID 2000 before generating the configuration or starting Syncthing. If the tool is missing or the switch fails, startup stops and the error is recorded in `syncthing.log`.

### DNS Note

Many Android devices lack `/etc/resolv.conf`, which prevents statically-linked Go binaries (including Syncthing) from resolving domain names. Syncthing is a pure-Go static binary whose resolver **hardcodes `/etc/resolv.conf` -- there is no startup option to point it at custom DNS servers** (verified against the official source: none of `serve`'s flags concern DNS). The module therefore has no choice but to ship a `resolv.conf` (8.8.8.8 / 1.1.1.1) that Magisk mounts systemlessly into `/system/etc`.

Note that this file mainly affects static Go binaries that read it; Android's own resolution path (netd/bionic) is unaffected. However, Syncthing's name resolution will not follow system-configured private DNS or VPNs -- if your network blocks both public resolvers, edit the `resolv.conf` shipped in the module.

---

<p align="center"><a href="https://github.com/100pangci">100pangci</a> &nbsp; · &nbsp; <a href="#project-top">↑ Syncthing-for-magisk</a></p>
