# omp-cef

**简体中文** | [English](README.md)

![Version](https://img.shields.io/github/v/release/aurora-mp/omp-cef?include_prereleases&label=version)
![License](https://img.shields.io/github/license/aurora-mp/omp-cef)
[![Wiki](https://img.shields.io/badge/docs-wiki-blue)](https://github.com/aurora-mp/omp-cef/wiki)
![CEF](https://img.shields.io/badge/CEF-158.0.3-blue)
![SA--MP](https://img.shields.io/badge/SA--MP-0.3.7%20%7C%200.3.DL-orange)
![open.mp](https://img.shields.io/badge/open.mp-supported-brightgreen)
[![Discord](https://img.shields.io/discord/1384880714377465876?label=Discord&logo=discord&logoColor=white&color=5865F2)](https://discord.gg/Jv95ygPSNY)

面向 **open.mp** 与 **SA-MP** 的客户端/服务端 CEF 插件。

`omp-cef` 把 Chromium Embedded Framework 嵌入 GTA San Andreas Multiplayer 客户端，让服务端可以用多种渲染模式构建基于浏览器的界面：Overlay2D、World2D 和 WorldObject3D。

本仓库 fork 自 [aurora-mp/omp-cef](https://github.com/aurora-mp/omp-cef)，包含额外的客户端改进，并支持全部七个 SA-MP 0.3.7 客户端版本。

## 功能特性

- 在 GTA SA 内部进行 CEF 离屏渲染
- Overlay2D 浏览器渲染，用于 HUD 和菜单
- 浏览器图层，用于控制哪些 2D 界面显示在最上层
- World2D 浏览器渲染，定位在世界坐标处
- WorldObject3D 浏览器渲染，通过替换物体贴图实现
- 打包的服务端资源可通过 `http://cef/...` 访问
- Pawn natives 与回调
- JavaScript <-> Pawn/C# 事件桥接
- 焦点、光标、输入和音频控制
- 将游戏画面截取为 RGBA 帧并暴露给 CEF 界面
- 支持自定义 ESC 菜单
- 支持自定义 TAB 菜单（计分板）
- 安全的客户端/服务端握手与 UDP 传输

## 文档

完整文档见 GitHub Wiki：

https://github.com/aurora-mp/omp-cef/wiki

## 支持的客户端

- SA-MP 0.3.7-R1
- SA-MP 0.3.7-R2
- SA-MP 0.3.7-R3
- SA-MP 0.3.7-R3-1
- SA-MP 0.3.7-R4
- SA-MP 0.3.7-R5-1
- SA-MP 0.3.DL-R1

## 当前 CEF 版本

```txt
158.0.3+g8c29be2+chromium-158.0.8127.18
```

## 仓库结构

```txt
src/
  client/          # 客户端插件（CEF 离屏 + DX9 + SA:MP 钩子）
  server/
    common/        # 网络核心、会话、资源、协议
    omp/           # open.mp 组件（桥接 + 生命周期 + natives）
    samp/          # SA-MP 插件（桥接 + 生命周期 + natives）
   shared          # 共享的协议/类型（数据包、序列化、通用工具）
deps/              # 依赖（minhook、sdk 等）
vcpkg.json         # vcpkg 清单（使用 manifest 模式时）
CMakeLists.txt
CMakePresets.json  # CMake 预设（供 VS/CMake 使用的 configure/build 预设）
```

## 构建

构建依赖与详细的环境配置步骤记录在 Wiki 中：

https://github.com/aurora-mp/omp-cef/wiki

简而言之：

- Visual Studio 2022
- CMake
- vcpkg
- Windows SDK
- 客户端（GTA SA / SA-MP）使用 x86 目标

## 示例

- Overlay2D HUD
- World2D 浏览器
- WorldObject3D 浏览器
- JavaScript <-> Pawn 事件
- 浏览器生命周期
- 隐藏浏览器导航
- 压力测试

## 贡献

欢迎提交 Pull Request <3。

## 许可证

见仓库许可证。
