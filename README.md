# Sensus Music

面向 Volvo Sensus（Windows CE 7 / ARM）的本地音乐播放器项目。项目独立于 Sensus Tetris，沿用它的车机启动、全屏窗口和触摸坐标处理。

当前是开发底座：可以进入全屏并切换「正在播放」和「曲库」两个页面。还未接入文件扫描、音频解码或车机播放。

## 桌面预览

需要 Python 3.9 和 PySide2。在仓库根目录打开 CMD：

```bat
py -3.9 -m venv .venv
.venv\Scripts\python.exe -m pip install PySide2==5.15.2.1
.venv\Scripts\python.exe preview.py
```

按 Alt+F4 关闭。已有预览环境的机器也可直接运行 `preview.cmd`，或通过 `MUSIC_PREVIEW_PYTHON` 指定 Python 路径。桌面预览使用同一份 QML，不需要车机 SDK。

## 车机版构建

需要 Sensus SDK、Visual Studio 2008 和 Qt 5.1.1 CE7 ARM 工具链。在 CMD 设置实际路径后运行：

```bat
set "SENSUS_SDK=C:\path\to\sensus-sdk\sdk"
set "VS2008_VARS=C:\path\to\vsvars32.bat"
set "QMAKE_CE=C:\path\to\qt-ce7\bin\qmake.exe"
build-ce7.cmd
```

`SENSUS_SDK` 指向包含 `spa\sensus_spa.pri` 的目录。编译产物是 `app\SensusMusic.exe`，QML 内置。首次打包时给音乐播放器分配独立的 `PackageID`，之后同一个 ID 每次重新打包都要增加 `ApplicationVersion`。

## 下一步

1. 在车机上用短 PCM WAV 样本验证声音输出，以及与原车音量、静音和媒体切换的关系。
2. 添加 U 盘曲目扫描和选曲，再实现播放、暂停和进度。
3. 确认实车输出路径后，再添加 MP3 等格式及中文界面。
