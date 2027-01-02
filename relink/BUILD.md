# 崛起移动用药 / Rise Mobile Medicine · 2.2

`rise-mobile-medicine` · MHGU 1.4.0 · Relink Native ABI 17 (992 bytes) · Windows x64 / Android ARM64

## 中文

从 `relink/` 运行命令。先按 [RUNTIME.md](RUNTIME.md) 准备 SDK 和工具链。将 `$sdk` 指向包含 `runtime/mod_native.h` 的 SDK 根目录，`$run` 指向 `02_build/latest/runs/` 下带 `.mhgu-task` 文件的新目录。重新生成内部 ARM32 输入还需将 `arm-none-eabi-gcc` 加入 PATH。

Relink 2.2 更新了共用 Hook 的参数传递和挂点报告，沿用 2.1.0 的用药逻辑。输入清单中请保持 `version` 为 `2.1.0`，原生构建器会将输出版本设为 `2.2`。

安装 Python 的 `zstandard`。在 `04_assets/MHRS_dump/0100559011740000/romfs/` 下提供自备 Switch 版《崛起：曙光》的 `re_chunk_000.pak.patch_001.pak` 和 `re_chunk_000.pak.patch_011.pak`。生成的姿势与持剑臂数据只留在本地。

把 `$run/items/romfs/` 作为输入。请与猎人动作内置用药二选一。

## English

Run the commands from `relink/`. Follow [RUNTIME.md](RUNTIME.md) for the SDK and toolchains. Set `$sdk` to the SDK root containing `runtime/mod_native.h` and `$run` to a fresh directory under `02_build/latest/runs/` with a `.mhgu-task` file. Rebuilding the internal ARM32 input also requires `arm-none-eabi-gcc` on PATH.

Relink 2.2 updates shared hook argument handling and registration reporting while retaining the 2.1.0 gameplay logic. Keep `version` at `2.1.0` in the input manifest. The native builder sets the output to `2.2`.

Install Python's `zstandard`. Supply your own Switch Rise/Sunbreak files `re_chunk_000.pak.patch_001.pak` and `re_chunk_000.pak.patch_011.pak` in `04_assets/MHRS_dump/0100559011740000/romfs/`. Keep the generated pose and sword-arm data local.

Use `$run/items/romfs/` as input. Enable only one implementation of mobile medicine if Hunter Movement also includes it.

## 构建命令 / Build commands

1. 需要重建内部输入时执行以下命令。Run this step to regenerate the internal input.

```powershell
python -B -X utf8 01_plugins/rise_mobile_medicine/build.py --output "$run/items"
```

2. 按 [RUNTIME.md](RUNTIME.md) 暂存私有输入和清单，选择 `rise_mobile_medicine`。Stage the private input and manifest as described in [RUNTIME.md](RUNTIME.md), using `rise_mobile_medicine`.

```powershell
python -B -X utf8 01_plugins/_shared/runtime_batch/build.py $run $sdk Windows Android rise_mobile_medicine
```

两端输出位于 `$run/<platform>/runtime_mods/rise-mobile-medicine/`。ARM32 中间文件只用于构建，请勿安装。公开源码未附私有输入，本次整理未重建完整成品或复测游戏。

Both targets write to `$run/<platform>/runtime_mods/rise-mobile-medicine/`. The ARM32 intermediate is for build use only. Do not install it. Private inputs are excluded. The full release and in-game tests were not rerun for this source snapshot.

### 动作格式参考 / Motion format references

- [alphazolam, fmt_RE_MESH-Noesis-Plugin](https://github.com/alphazolam/fmt_RE_MESH-Noesis-Plugin/tree/7950d27bf521f90bf250a9d43239957018d2a294)
- [PredatorCZ, RevilLib](https://github.com/PredatorCZ/RevilLib/tree/e17f9718ea571f040a7e1f331c28a4d45a6066b5/src/reng)

## Runtime 服务 / Runtime services

使用 ABI 17 的 Runtime 回调和游戏原生接口。构建时仅映射明确支持的导入，运行时不再查询 Forge 服务。存档接口使用相对路径 save_0/。Linux 构建需将 MinGW-w64 放入 PATH，并用 MHGU_ANDROID_CLANG 指向 NDK Clang。ARM 输入、工具链与游戏资源由构建者在本地准备。

The ABI 17 adapter binds an explicit list of imports to Runtime callbacks and game functions. It no longer queries Forge at runtime. Save paths are relative to save_0. For Linux builds put MinGW-w64 on PATH and set MHGU_ANDROID_CLANG to the NDK Clang executable. Supply the ARM inputs, toolchains and game resources locally.

Windows x64 在 Linux Wine 下用 15 个模块正反序进任务并正常退出。覆盖设置回读、菜单关联、显隐和结算减速。未覆盖全部玩法分支。Android ARM64 仅交叉编译。

Windows x64 ran under Wine with 15 modules in both orders. Tests covered quest entry, normal exit, settings reload, menu discovery, visibility and quest slowdown. Some gameplay branches remain untested. Android ARM64 was cross-compiled only.
