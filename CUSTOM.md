# KuroCat 定制版

本仓库保存本次定制源码，原版来自 https://github.com/chanke17/KuroCat 。

- 当前 Windows 定制版为 v1.7.13。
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
当前程序内检查更新仍连接原版发布地址。建立自有发布渠道和修改更新器之前，
定制版通过分享包手动更新。

## 当前验证记录

原工作目录 Windows v1.7.13 已完成 MSVC 构建并运行。
文件拖放入口的延迟松手、双文件成功计数、单次凭据、过期和未命中拒绝、
混合批次后续项回收已通过临时文件回归。
音效检查确认三声渐弱且无削波。实际设备听感由用户确认。
迁入本仓库后独立 MSVC x64 构建已通过，源码快照完整。

## 仓库状态

GitHub 登录暂未完成，仓库先保存在本地，尚未创建云端 origin。
本地提交使用 Codex <codex@localhost> 标记自动整理的源码快照。
以后登录成功后，可以创建自己的 GitHub 仓库，再添加 origin 并推送 custom/main。
upstream 只用于读取原版更新。

