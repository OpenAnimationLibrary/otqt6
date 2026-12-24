# OTQt6

The first milestone is a Windows x64 Qt6 build that launches OpenToonz, draws a stroke and reopens the saved scene. Keep changes limited to the Qt6 port. Use Windows runners only. Review shared changes for Apple Silicon portability and identify any untested assumptions.

## Baseline

Imported [OpenToonz master](https://github.com/opentoonz/opentoonz/commit/c09fc4483c18d1ae985f31ac593c92a156e47e5d) with history. Upstream workflows are deliberately excluded. Merge future master updates separately from migration patches and review workflow changes before pushing. Keep unrelated features in their own repositories.

## Windows migration checklist

Source inspection only. No Qt6 build or runtime result yet.

| Area | Evidence or risk | Next test |
| --- | --- | --- |
| Configure | toonz/sources/CMakeLists.txt requires Qt5 and Script. 20 CMakeLists.txt files reference Qt5:: targets. | Configure with MSVC x64 and a clean Qt6 prefix. Record missing modules and reject any Qt5 linkage. |
| Scripting | 17 source-tree files mention QScriptEngine. | Map bindings to QJSEngine and compare script results and errors. If isolated temporarily, label the build and list unavailable commands. |
| Viewer | Five source-tree files mention QGLWidget. | Inspect active uses and test context creation, framebuffer handling, zoom, preview and HiDPI drawing. |
| Pen input | Upstream Windows CI installs a customized Qt 5.15.2 WinTab package. | Start with stock Qt6. Compare mouse, Windows Ink and WinTab separately. Check pressure, single dots, stroke release and 150% display scaling. |
| Packaging | A development machine can mask missing DLLs. | Launch the packaged build without Qt on PATH. Draw on vector, Toonz raster and raster levels, save, reopen and render. |

## Reporting results

Record the upstream and OTQt6 commits, Qt and MSVC versions, Windows version, reproduction steps, expected and observed behavior, and logs or artifact link. Distinguish passed, failed, blocked and untested. Give each workaround a removal condition and describe any user-visible limitation. Keep platform-specific code guarded and avoid x86-only assumptions in shared code. Prepare small upstream proposals with a reproducible test for each confirmed fix.
