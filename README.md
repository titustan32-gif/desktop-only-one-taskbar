# One taskbar on empty desktop — v2.2

A native-policy extension of **Taskbar auto-hide when maximized** by m417z. When exactly two monitors have no visible, non-minimized application windows, choose which taskbar remains expanded, let both auto-hide, or retain normal behavior. The shell handles visibility and animation; the extension does not force taskbar windows offscreen.

## Demo

![Click-to-hide and independent hover restoration](taskbar-click-demo.gif)

## Installation (local testing)

1. In Windhawk, disable **Taskbar auto-hide when maximized**. Do not enable it alongside this standalone fork: both hook the same native policy.
2. Create or edit a local mod, paste `desktop-only-one-taskbar.wh.cpp`, compile, enable it, and open Settings.
3. Keep Windows taskbar auto-hide enabled. **Taskbar Autohide Instant Show** can provide slide styles and native delays. If multiple animation mods conflict, choose only one to control slide speed/easing.
4. To undo, disable this fork and re-enable the original mod.

## Settings

| Setting | Default | Behavior |
| --- | --- | --- |
| Taskbars on empty desktops | Windows primary | Keeps the primary, left, or right display's taskbar expanded; Both monitors permits independent native auto-hide; Normal uses the original maximized/intersected behavior. In the proposed upstream patch, Normal is the default. |
| Click empty desktop to hide taskbar | Off | When both monitors are empty, click bare wallpaper to temporarily allow auto-hide for that monitor. A hover at the taskbar edge or an application opening resets this override. Desktop icons are excluded. A low-level mouse hook is active only while this switch is on; it does not intercept clicks or record click history. |
| Mode | Intersected | When apps are open, choose standard behavior: auto-hide when maximized or intersecting a taskbar, only when maximized, or never hide. |
| Apply only to foreground window | Off | Limit the original maximize/intersection policy to the foreground app. |
| Excluded programs | Empty | Apps excluded from the original window-triggered hide policy. Values can be executable names, absolute paths or app IDs. |
| Primary monitor only | Off | Restrict the original maximize/intersection policy to the primary monitor. The explicit empty-dual-display setting still controls empty desktops. |
| Customize old taskbar on Windows 11 | Off | Original compatibility option for legacy taskbar implementations such as ExplorerPatcher. Not newly tested. |

### Slide and hover timing

Use **Taskbar Autohide Instant Show** for its unhide delay, hide delay, show/hide duration, frame rate, and animation type. The fork does not add a second animation engine. The native auto-hide timing is separate from the empty-desktop policy.

## Verification and limitations

- Installed standalone v2.2: working on one Windows 11 x64 machine with two 2560×1440 monitors; click-to-hide enabled. The owner reported v2.1 working perfectly. In the v2.2 live demo, left click retracted the left taskbar from 48 px to 2 px and left-edge hover restored it to 48 px. After the pointer left that edge and the right wallpaper was clicked, both bars were retracted; right-edge hover restored the right bar independently. See the [recorded taskbar-only GIF](taskbar-click-demo.gif).
- Both the local code and the rebased upstream candidate passed Windhawk's Windows C++ syntax check. The latter is not installed or runtime tested.
- The rebase targets the original author's current development-branch source blob `ca73c15776a3bf1e9b724900ec9e6c53a3f1b765`, which contains changes beyond the installed 1.2.6 source. The patch applies cleanly and reproduces the candidate.
- 22 simulated assertions exercise the actual empty-desktop policy function: left/right primary, mixed resolutions, vertical fallback, both/normal, click override and reset, and one/three-monitor fallback. This is **not** physical hardware testing of those layouts.
- On vertically stacked monitors, left/right selection falls back to Windows primary. Empty-desktop overrides deliberately require exactly two active displays. Shell internals and different Windows versions, scaling, taskbar extensions, and animation combinations still require runtime testing.
- Existing original settings in the current development branch may differ from the standalone source, including additional foreground/window modes. The upstream patch preserves those features and defaults.

## Upstream contribution and license

`upstream-empty-desktop.patch` is a proposed feature patch for m417z's development branch. It retains the original mod identity and version for the maintainer to review, and defaults to Normal (the prior behavior). Do not install this patched version alongside the original.

The standalone source and patch are GPL-3.0-only, based on the GPL v3.0 source maintained by [m417z](https://github.com/m417z/my-windhawk-mods). Extensions: titustan32-gif, with AI assistance. See [GNU GPL v3](https://www.gnu.org/licenses/gpl-3.0.html).


**Upstream review:** [Windhawk feature request #9286](https://github.com/ramensoftware/windhawk-mods/issues/9286). This standalone mod is public on GitHub but is not yet listed in Windhawk's official catalog.
