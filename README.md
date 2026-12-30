## [当前源码 / Current source · v2.2-Relink](relink/BUILD.md)

`rise-mobile-medicine` · [源码 / Code](relink/01_plugins/rise_mobile_medicine/mobile_medicine.c) · [构建说明 / Build guide](relink/BUILD.md)

本次更新仅同步 Relink 正式版源码和构建资料。安装包与 Release 保持原样，下方既有下载对应各自标注的版本。构建所需的游戏资源、工具链和私有输入请在本地准备。

This update adds the current Relink source and build notes only. Existing packages and releases retain their listed versions. Supply the required game assets, toolchain and private inputs locally.

---

# 崛起移动用药 · Rise Mobile Medicine

**v2.1.0-Recomp** · MHGU 1.4.0 · Windows Recomp 0.22.2 · Forge 2.0.0

[中文](#中文) · [English](#english)

## 中文

[下载安装包](https://github.com/Akumi-xu/MHGU-Rise-Mobile-Medicine/releases/download/v2.1.0-Recomp/Rise-Mobile-Medicine-v2.1.0-Recomp.zip) · [发布页](https://github.com/Akumi-xu/MHGU-Rise-Mobile-Medicine/releases/tag/v2.1.0-Recomp)

从 GU 原生道具栏用药，推摇杆走路，按住冲刺加速。回复药和回复药 G 分段回复。片手剑持刀时按防御＋道具键，短按防御不再额外消耗冲刺耐力。

本版调整了片手剑持药手势、坡地支撑脚、大角度转向、收刀接药和喝完接步。提前按回避只判定一次，耐力不足时不会延迟翻滚。首口前回避不扣药，首口后只保留已回复的体力。

退出游戏，把旧版和旧轮盘版移出 mods 备份。崛起风格猎人动作已内置移动用药，两者只启用一个。把安装包里的 romfs 放到 `mods/Rise Mobile Medicine/`，保留插件原名。无需配置，卸载时移走该目录。

Windows Recomp 0.22.2、Forge 2.0.0、MHGU 1.4.0，60 fps 单人公会训练。片手剑和太刀测试覆盖了走跑切换、转向、回避、收刀接药和坡地走落。本版未测其他武器、其他 MOD 共装、安卓和联机。

### 从源码构建

构建需要自己的《怪物猎人 崛起：曙光》Switch 版 romfs 转储、Python 3.10 或更新版本、requirements.txt 所列的 zstandard 0.25.0，以及 ARM32 交叉编译器 arm-none-eabi-gcc。实测使用 Python 3.13 和 xPack GCC 15.2.1。构建器从 patch_001 和 patch_011 两个 PAK 读取动作。[xPack GCC 安装指南](https://xpack-dev-tools.github.io/arm-none-eabi-gcc-xpack/docs/install/)

~~~powershell
# 如果编译器未加入 PATH，可设置 ARM_CC
$env:ARM_CC = 'C:\toolchain\bin\arm-none-eabi-gcc.exe'
python build.py --sunbreak-romfs 'D:\your-sunbreak-dump\romfs'
~~~

## English

[Download the mod](https://github.com/Akumi-xu/MHGU-Rise-Mobile-Medicine/releases/download/v2.1.0-Recomp/Rise-Mobile-Medicine-v2.1.0-Recomp.zip) · [Release page](https://github.com/Akumi-xu/MHGU-Rise-Mobile-Medicine/releases/tag/v2.1.0-Recomp)

Use medicine from the native GU item bar. Move with the stick and hold Sprint to speed up. Potions and Mega Potions heal in stages. With Sword and Shield drawn, press Guard + Use Item. Tapping Guard no longer spends extra sprint stamina.

This update adjusts the Sword and Shield drinking pose, foot placement on slopes, sharp turns, item use after sheathing and movement after drinking. Buffered evades are checked once, so low stamina cannot trigger a delayed roll. Evading before the first sip saves the potion. Afterwards you keep only the health already restored.

Close the game and back up older versions and the radial menu bundle outside mods. Rise Style Hunter Movement already includes mobile medicine. Enable only one. Place romfs under `mods/Rise Mobile Medicine/` and keep the plugin filename. No configuration is required. Move the folder out to uninstall.

Tested in solo Guild training at 60 fps on Windows Recomp 0.22.2, Forge 2.0.0 and MHGU 1.4.0. Sword and Shield and Long Sword trials covered speed changes, turns, evasion, drinking after sheathing and walking off slopes. Other weapons, mod combinations, Android and multiplayer remain untested in this release.

### Build from source

The build needs your own Nintendo Switch Monster Hunter Rise: Sunbreak romfs dump, Python 3.10 or newer, zstandard 0.25.0 from requirements.txt, and the ARM32 cross-compiler arm-none-eabi-gcc. Verified with Python 3.13 and xPack GCC 15.2.1. The builder reads motion data from the patch_001 and patch_011 PAKs. [xPack GCC setup](https://xpack-dev-tools.github.io/arm-none-eabi-gcc-xpack/docs/install/)

~~~powershell
# Set ARM_CC if the compiler is not on PATH
$env:ARM_CC = 'C:\toolchain\bin\arm-none-eabi-gcc.exe'
python build.py --sunbreak-romfs 'D:\your-sunbreak-dump\romfs'
~~~

## 致谢 / Credits

- Akumi-xu · MOD 制作与实测 / Mod development and playtesting
- 使用 OpenAI Codex 协助开发 / Developed with assistance from OpenAI Codex
- RE Engine 动作格式参考 / RE Engine motion-format reference. [RevilLib](https://github.com/PredatorCZ/RevilLib/tree/e17f9718ea571f040a7e1f331c28a4d45a6066b5)
- 游戏与动作素材归 Capcom 所有 / Game and animation assets belong to Capcom.
