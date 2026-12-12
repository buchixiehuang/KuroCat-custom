# KuroCat 定制版

本仓库保存本次定制源码，原版来自 https://github.com/chanke17/KuroCat 。

- 当前 Windows 定制版为 v1.7.16。
- 原版基线为 v1.7.3，提交 202bcc396da0ec8145b4658adb415671a2fb25a5。
- 定制分支为 custom/main，upstream 远程用于跟踪原版。
- 本地 v1.7.4 至 v1.7.13 的改动在建立仓库前已经发生，本仓库以一次源码快照导入，未伪造历史提交。

## 已保存的定制功能

- Windows 的 FatCat 指针资源、启停和指针大小设置。
- 呼噜声新增仅摸头模式。
- 文件拖放到猫咪桶口，调用 Windows 回收站并按实际成功数量显示反馈。
- 大号银色卡通桶，根据文件位置换侧和跟随，猫爪握住桶沿。
- 猫眼色桶口扩散光晕，带黑色描边、渐显上浮的回收符号和 +N。
- 三次渐弱、提亮高频的桶声，设置中带独立音量滑块。
- 防止鼠标松开先于 WM_DROPFILES 导致投放拒绝，消费单次投放凭据。
- 每项独立回收，保留后续有效项目的处理机会。

部分早期呼噜/拖放代码存在 macOS 和 Linux 移植，最近的绘制和音效改进以 Windows 为目标。这两个端尚未达到本 Windows 定制版的功能和验证状态。

## 构建 Windows

在 Visual Studio 的 x64 Native Tools 命令行运行 windows\build.bat。
windows/audio/trash-drop.pcm 为内嵌音源，许可见同目录 LICENSE.txt。
默认猫和音效均编入 EXE。

## 合并原版更新

1. 确认 custom/main 工作区干净，保留当前版本的备份或标签。
2. 执行 git fetch upstream --tags。
3. 查看 git log HEAD..upstream/main 和 git diff HEAD...upstream/main。
4. 从 custom/main 创建 integrate/upstream-日期 分支。
5. 执行 git merge --no-commit upstream/main，逐项处理冲突。
6. 重点检查 windows/src/main.cpp、CatPhysics.hpp、CatRenderer.hpp、
   KeySoundPlayer.hpp、CursorSkin.hpp、RecycleFiles.hpp、共享声音代码及资源文件。
7. 构建 Windows 并验证左右跟随、旋转翻转命中、多文件计数、鼠标松手、
   拒绝无效投放、指针恢复、呼噜模式和音量保存。
8. 审查后合并回 custom/main，再打 custom-v版本号 标签。

原版版本号与定制版本记录应分开管理，不能通过覆盖目录的方式升级。
Windows v1.7.14 起，程序内检查更新连接 https://github.com/buchixiehuang/KuroCat-custom/releases/latest 。
发布标签使用标准版本号，例如 v1.7.14；Windows 资源名固定为 KuroCat-Windows-x64.exe。
GitHub Release 必须有该 EXE 资源及 SHA-256 digest，程序校验相同才可安装。
首次从旧版迁入此渠道，需要手动运行 v1.7.14。
朋友之后可在程序里检查定制更新。没有配置原版镜像回退。

原版 macOS/Linux 自动发布和网页部署 workflow 已保存在 .yml.disabled 文件中。
定制仓库只自动编译 Windows 和验证更新校验逻辑，不自动发布安装包。
发布前人工完成合并、功能检查并更新版本，再创建正式 Release、上传 EXE，
下载已发布资源并核对 SHA-256。CI artifact 是构建产物，朋友从 Releases 获取正式版本。

## 当前验证记录

原工作目录 Windows v1.7.13 已完成 MSVC 构建并运行。
文件拖放入口的延迟松手、双文件成功计数、单次凭据、过期和未命中拒绝、
混合批次后续项回收已通过临时文件回归。
音效检查确认三声渐弱且无削波。实际设备听感由用户确认。
迁入本仓库后独立 MSVC x64 构建已通过，源码快照完整。

## 仓库状态

公开仓库为 https://github.com/buchixiehuang/KuroCat-custom 。
本地维护分支为 custom/main，upstream 跟踪原版，只允许获取。
本地整理快照的提交作者标记为 Codex <codex@localhost>。

## v1.7.15

新增 Windows 键盘基础模型1/2切换；模型2采用圆角底座、细边框、窄键隙，修正小尺寸下五个符号的粗重感。坐姿和拎起共用设置，重启保存。本次从 v1.7.14 基线单独移植，不包含心愿互动或四足造型预览。MSVC x64 构建通过。

感谢原作者 chanke17 和 KuroCat 贡献者；本仓库是基于原版的第三方定制版。


## v1.7.16

修复启动时自定义指针大小未按设置中的百分比同步应用的问题。启动时在主窗口和定时器就绪后启动指针缩放更新，沿用已有异步更新流程。基于原版 KuroCat 的公开定制版，感谢 chanke17 和所有贡献者。
