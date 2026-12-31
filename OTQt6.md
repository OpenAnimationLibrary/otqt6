# OTQt6

The first milestone is a Windows x64 Qt6 build that launches OpenToonz, draws a stroke and reopens the saved scene. Keep changes limited to the Qt6 port. Use Windows runners only. Windows is the sole build, test and review target. Apple Silicon review and validation are outside this repository’s scope.

## Baseline

Imported [OpenToonz master](https://github.com/opentoonz/opentoonz/commit/c09fc4483c18d1ae985f31ac593c92a156e47e5d) with history. Upstream workflows are deliberately excluded. Merge future master updates separately from migration patches and review workflow changes before pushing. Keep unrelated features in their own repositories.

## Windows x64 dependencies

OTQt6 follows the [CY2027 VFX Reference Platform](https://vfxplatform.com/#reference-platform)
for C++20, MSVC Build Tools 14.44 or newer, Windows SDK 10.0.22621 or newer,
Qt 6.8.x and Boost 1.91. Use the Windows Qt6 workflow for the current setup.
The inherited OpenToonz Windows instructions describe the Qt 5 build.

Use a fresh build directory when switching kits. Point `QT_PATH` at the
MSVC x64 Qt kit and `BOOST_ROOT` at the extracted [Boost 1.91.0](https://www.boost.org/releases/1.91.0/)
directory containing `boost/version.hpp`. No compiled Boost libraries are required.
CI uses Qt 6.8.3 and verifies the Boost archive before extracting its headers.

### Which other CY2027 components does OTQt6 use?

The table covers direct dependencies of the Windows application. It excludes
libraries that may be compiled into third-party binaries such as OpenCV.

| CY2027 components | Current use |
| --- | --- |
| Python 3.13.x | Python runs development checks, including the CI compression test. The application does not embed Python. |
| PyQt 6.8.x, PySide 6.8.x, NumPy 2.4.x | Unused by OTQt6. The application uses Qt's C++ API. |
| OpenEXR 3.5.x, Imath 3.2.x | The default EXR reader and writer use TinyEXR. |
| OpenColorIO 2.6.x, ACES 2.0 | No direct color pipeline integration. |
| Alembic 1.8.x, FBX 2020.2–2020.latest, OpenSubdiv 3.8.x, OpenVDB 14.x, Ptex 2.5.x | No direct scene, geometry, volume or texture integration. |
| oneMKL 2025, oneTBB 2023.x | Neither is a direct dependency. OTQt6 uses OpenBLAS. |

Linux and macOS toolchain targets are outside this Windows build. Recheck
the [platform table](https://vfxplatform.com/#reference-platform) when
adopting a listed component or changing the target year.

## Original Windows migration checklist

The following notes describe the initial source inspection before the Qt 6 port.

| Area | Evidence or risk | Next test |
| --- | --- | --- |
| Configure | toonz/sources/CMakeLists.txt requires Qt5 and Script. 20 CMakeLists.txt files reference Qt5:: targets. | Configure with MSVC x64 and a clean Qt6 prefix. Record missing modules and reject any Qt5 linkage. |
| Scripting | 17 source-tree files mention QScriptEngine. | Map bindings to QJSEngine and compare script results and errors. If isolated temporarily, label the build and list unavailable commands. |
| Viewer | Five source-tree files mention QGLWidget. | Inspect active uses and test context creation, framebuffer handling, zoom, preview and HiDPI drawing. |
| Pen input | Upstream Windows CI installs a customized Qt 5.15.2 WinTab package. | Start with stock Qt6. Compare mouse, Windows Ink and WinTab separately. Check pressure, single dots, stroke release and 150% display scaling. |
| Packaging | A development machine can mask missing DLLs. | Launch the packaged build without Qt on PATH. Draw on vector, Toonz raster and raster levels, save, reopen and render. |

## Reporting results

Record the upstream and OTQt6 commits, Qt and MSVC versions, Windows version, reproduction steps, expected and observed behavior, and logs or artifact link. Distinguish passed, failed, blocked and untested. Give each workaround a removal condition and describe any user-visible limitation. Keep platform-specific code guarded. Prepare small upstream proposals with a reproducible test for each confirmed fix.

## Windows tablet input

Choose **Preferences → Touch/Tablet Settings → Tablet Input** and restart
OpenToonz. The choice is stored as `windowsTabletInput` in `preferences.ini`.
Changing it leaves the driver settings and both legacy Qt 5 preferences intact.

| Choice | Startup behavior |
| --- | --- |
| Automatic (default) | Leave Qt's tablet handling unchanged. |
| Windows Ink | Disable the WinTab context. The tablet driver must supply Windows pointer events. |
| WinTab | Ask Qt to open a WinTab context. If the driver is unavailable, the ordinary Qt path remains available. Restart after reconnecting the tablet to retry. |

The panel reports the WinTab context for this session and the source of the last
pen press separately. A context can be active while a driver also delivers
Windows pointer events. The application does not discard or synthesize strokes
in response to the choice.

The Windows adapter uses the [private Qt 6.8.3 API](https://github.com/qt/qtbase/blob/v6.8.3/src/plugins/platforms/windows/qwindowsapplication.cpp#L59-L73).
Only the adapter links Qt's private headers. Other Qt versions, missing private
headers or `-DWITH_WINTAB=OFF` leave selection disabled and preserve the saved
choice. Verify the interface, selector test and hardware cases on another kit
before extending the version check. Retire the private code if Qt exposes a
supported equivalent.

### Pen regression check

1. Keep the driver settings fixed. Restart for each input choice. Check the
   session status, tap the canvas and verify the last pen source.
2. Tap ten times without dragging. Expect ten marks, each undoable once.
   Repeat on vector, Toonz raster and raster levels. Save and reopen.
3. Compare pressure ramps, fast strokes, eraser, barrel buttons and mouse
   input at 100% and 150% display scaling. Check for duplicate marks.
4. Without a WinTab driver, request WinTab and restart. Confirm the fallback
   message, normal mouse operation and a retained choice on the next launch.
