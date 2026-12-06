<p align="center">
  <img src="icon.png" width="128" alt="Nyaa Paper icon">
</p>

<h1 align="center">Nyaa Paper</h1>
<p align="center">
  <em>Steam Workshop wallpapers on Linux. Per-monitor, per-GPU, playlists, one Flatpak</em>
</p>

<p align="center">
  <a href="LICENSE.txt"><img src="https://img.shields.io/badge/license-AGPL%20v3-blue"></a>
  <a href="https://github.com/diode701/nyaapaper/releases"><img src="https://img.shields.io/github/v/release/diode701/nyaapaper?include_prereleases&label=latest"></a>
</p>

---

Nyaa Paper lets you browse your Wallpaper Engine workshop subscriptions, tweak
each wallpaper's properties, and give every monitor its own wallpaper, settings
and GPU. Playlists can rotate wallpapers on a timer, and since a background
daemon runs them, closing the window does not stop anything.

It is a rewrite of the original JavaFX app, which still lives on the `java`
branch. The design and behaviour are the same, but the app is now two native
processes shipped as a Flatpak that bundles its own engine, so there is no Java
to install and no JVM heap to tune.

```
nyaa-paperd    Rust daemon   owns the wallpaper engines, scans the workshop,
                             runs playlists, keeps going when the window closes
nyaa-paper-qt  C++ / QML     the window: title, library, properties, playlists, settings
```

The two talk over D-Bus (`org.nyaa.Paper`, with the interfaces in
`interfaces/*.xml`). The client builds the full engine command line, and the
daemon only starts, schedules and stops engines. This way the daemon never
needs to know what a wallpaper property is, and the UI can change without
touching it.

The wallpapers themselves are rendered by
[nyaa-wallpaperengine](https://github.com/diode701/nyaa-wallpaperengine), a fork
of [linux-wallpaperengine](https://github.com/Almamu/linux-wallpaperengine) that
carries the fixes this app needed, such as audio, web wallpapers, mouse input
and Flatpak support.

---

## What it can do

- Run different wallpapers on different screens, each with its own settings and its own GPU
- **Persistence** — settings are saved per monitor *and* per wallpaper when you apply them, and everything can be restored on the next launch. **Load last** brings back the saved settings of any wallpaper and monitor pair without applying them
- **Playlists** — one per monitor, sequential or random, with a configurable interval and a loop toggle. Video wallpapers play to the end of their actual length
- **Daemon** — closing the window, or even a crash, never stops a wallpaper, and reopening the app picks up whatever is running
- **Keyboard-first** — every view can be driven from the keyboard (`?` in the library shows the keys), and the mouse works everywhere too
- **Title screen** (skippable) and a library grid sized like the Java one, with animated previews that play always, on hover, or not at all for slow machines
- **Properties** read from each wallpaper's `project.json` — 10 types: booleans, sliders, colours, combos, text, group headers, text inputs, file/directory pickers and scene textures
- **Engine options** per monitor: volume, FPS limit, scaling, clamping, mouse, parallax, audio processing, fullscreen pause, particles
- **GPU per wallpaper**: Default, DRI_PRIME (with device number) or NVIDIA PRIME offload, plus the `__GL_THREADED_OPTIMIZATIONS=0` toggle
- **Screenshot on apply** into a folder you choose, one file per monitor, which is handy with pywal
- **Themes** — nine palettes, or colours taken from the current wallpaper, pywal or the system theme. The hover and selection styles, backdrop, tint and UI scale can all be changed
- **Monitor map** drawn from your real screen layout
- **Tray** (`--tray` starts hidden); start on login is set up by hand for now, see [Start on login](#start-on-login)
- Newly subscribed wallpapers show up live and unsubscribed ones disappear, while items that are not wallpapers (Wallpaper Engine "Asset" packs) are skipped
- If an engine exits on its own, the status bar tells you which monitor it was on

---

## Screenshots

<p align="center">
  <img src="docs/screens/title.png" alt="Title screen" width="800"><br>
  <em>Title screen — skippable</em>
</p>

<p align="center">
  <img src="docs/screens/library.png" alt="Library grid" width="800"><br>
  <em>Library — keyboard-navigated grid with animated previews</em>
</p>

<p align="center">
  <img src="docs/screens/properties.png" alt="Wallpaper properties" width="800"><br>
  <em>Properties — the wallpaper author's options, applied per monitor</em>
</p>

<p align="center">
  <img src="docs/screens/properties-engine.png" alt="Engine options" width="800"><br>
  <em>Engine tab — audio, frame rate, scaling, GPU, capture</em>
</p>

<p align="center">
  <img src="docs/screens/playlist.png" alt="Playlist manager" width="800"><br>
  <em>Playlists — per monitor, reorder, interval, sequential or random, loop</em>
</p>

<p align="center">
  <img src="docs/screens/settings.png" alt="Settings" width="800"><br>
  <em>Settings — palettes, theme source, look, paths, monitors, startup</em>
</p>

A walkthrough of the original Java version, which this port follows:
[demo video](https://www.youtube.com/watch?v=Xi-unn0jWRg).

---

## Install

### Flatpak (any distribution)

Download the bundle from [Releases](https://github.com/diode701/nyaapaper/releases), then:

```
flatpak install --user ./nyaa-paper-0.3.1-x86_64.flatpak
flatpak run io.github.diode701.NyaaPaper
```

The KDE runtime (`org.kde.Platform` 6.11) is pulled from Flathub automatically,
and the bundle carries everything else, the wallpaper engine included.

**You need** Wallpaper Engine installed through **Steam** (native Steam). Its
assets are read from your Steam folder at runtime, since they are paid content
and are never included in this package.

**Flatpak Steam** is not granted access by default yet. As a workaround, run:

```
flatpak override --user --filesystem=~/.var/app/com.valvesoftware.Steam/.local/share/Steam:ro io.github.diode701.NyaaPaper
```

then set the workshop path in Settings → Paths to
`~/.var/app/com.valvesoftware.Steam/.local/share/Steam/steamapps/workshop/content/431960`.

### Start on login

The Settings toggle is disabled for now, because inside the Flatpak the app
cannot write your desktop's autostart entry (autostart through the XDG
Background portal is in progress). Until then, set it up once by hand. The
`--tray` flag starts the app hidden in the tray, and it waits for your desktop
to be ready before opening.

**KDE Plasma, GNOME, XFCE, Cinnamon, MATE, LXQt, Budgie** (anything that
follows the XDG autostart standard): create
`~/.config/autostart/io.github.diode701.NyaaPaper.desktop`:

```
[Desktop Entry]
Type=Application
Name=Nyaa Paper
Exec=flatpak run io.github.diode701.NyaaPaper --tray
X-GNOME-Autostart-enabled=true
```

You can also add the app through your desktop's own autostart settings (KDE:
System Settings → Autostart, GNOME: Tweaks → Startup Applications) and append
`--tray` to its command.

**Compositors and window managers without XDG autostart:**

| | Add to your config |
|---|---|
| Hyprland | `exec-once = flatpak run io.github.diode701.NyaaPaper --tray` |
| Sway | `exec flatpak run io.github.diode701.NyaaPaper --tray` |
| i3 | `exec --no-startup-id flatpak run io.github.diode701.NyaaPaper --tray` |
| niri | `spawn-at-startup "flatpak" "run" "io.github.diode701.NyaaPaper" "--tray"` |

Without a tray host (plain GNOME, or a bare compositor) the app still starts,
after waiting at most 30 seconds. To stop it starting on login, delete the file
or the line. If you built from source instead of using the Flatpak, put the
path of your `nyaa-paper` launcher in place of
`flatpak run io.github.diode701.NyaaPaper`.

---

## Build from source

```
git clone https://github.com/diode701/nyaapaper.git
cd nyaa-paper
make daemon && make gui      # cargo build; cmake + ninja in gui/build
make test                    # Rust tests + C++ test suites
```

You need Rust (stable), Qt 6 (Quick, QuickControls2, DBus, Multimedia), CMake
and Ninja, plus a `linux-wallpaperengine` binary, set with
`NYAA_ENGINE=/path/to/binary` or in Settings → Paths.

To run it, start `daemon/target/debug/nyaa-paperd` and then
`gui/build/nyaa-paper-qt` (`--tray` starts it hidden). `NYAA_MOCK=1` runs the
window without a daemon.

To build the Flatpak, engine included:

```
scripts/flatpak.sh            # build and install for the current user
scripts/flatpak.sh bundle     # ...and write a .flatpak bundle
```

---

## Configuration

Everything lives in `~/.config/nyaa-paper/` (the Flatpak uses the same folder):

| File | What it holds |
|------|---------------|
| `config.json` | paths, look, startup, monitors — everything in Settings |
| `wallpapers.json` | saved settings per monitor and per wallpaper, with the last-applied one marked |
| `playlists/<monitor>.json` | one playlist per monitor |

Main `config.json` fields:

| Field | What it does |
|-------|-------------|
| `paths.workshop` | where your workshop subscriptions live |
| `paths.assets` | Wallpaper Engine's `assets` folder; empty = found automatically |
| `paths.engine` | engine binary; empty = the bundled one |
| `paths.pywal`, `paths.screenshots` | pywal cache; folder for screenshots on apply |
| `startup.persistOnStart` | restore every monitor's last wallpaper and settings when the app starts |
| `startup.autoStartOnBoot` | start in the tray on login (native installs only for now; see [Start on login](#start-on-login)) |
| `ui.*` | palette, theme source, hover/selection style, backdrop, tint, scale, title screen, extra monitor names |
| `preview.animation` | animated previews: `always`, `hover` or `off` |

A corrupt or missing `config.json` falls back to defaults instead of crashing.

---

## Usage

1. Open the app. The title screen offers Browse, Playlists, Settings, Quit (skip it in Settings).
2. Arrow keys move through the grid; the edges turn the page. `Enter` opens a wallpaper. `/` searches.
3. The properties view has two tabs, switched with `[` `]`: **Wallpaper** (the author's options) and **Engine** (volume, FPS, scaling, GPU, capture…).
4. Pick a monitor on the map (`1`–`9`, `0`, or click). **Load last** (`L`) restores saved settings. `Ctrl+Enter` applies. `A` adds the current setup to that monitor's playlist. `S` stops the wallpaper on that monitor.
5. Playlists (`M`): pick a monitor, reorder or remove entries, set mode, interval and loop, play / pause / next / previous.
6. Close the window. Wallpapers keep running in the daemon; the tray brings the window back.

---

## Keyboard shortcuts

### Title screen

| Key | Action |
|-----|--------|
| `↑` `↓` | Choose |
| `Enter` | Open |
| `M` | Playlists |
| `S` | Settings |
| `Q` | Quit (wallpapers keep running) |

### Library

| Key | Action |
|-----|--------|
| `↑` `↓` `←` `→` | Move; the edges turn the page |
| `N` `P` / `PgUp` `PgDn` | Previous / next page |
| `Enter` | Open properties |
| `/` | Search (`Esc` closes it) |
| `M` | Playlists |
| `S` | Settings |
| `G` | Cycle animated previews: always / hover / off |
| `?` or `H` | Show all keys |
| `F5` | Detect monitors again (any view; also Settings → Monitors → Detect) |
| `Ctrl+Q` | Quit (wallpapers keep running) |

### Properties

| Key | Action |
|-----|--------|
| `[` `]` | Wallpaper / Engine tab |
| `Ctrl+Enter` | Apply to the selected monitor |
| `1`–`9`, `0` | Select monitor 1–10 |
| `Ctrl+↑` `Ctrl+↓` | Previous / next monitor |
| `L` | Load last saved settings for this wallpaper on this monitor |
| `A` | Add to this monitor's playlist |
| `S` | Stop the wallpaper on this monitor |
| `Ctrl+L` | Mini playlist panel |
| `Esc` | Back to the library |

### Mini playlist panel

| Key | Action |
|-----|--------|
| `↑` `↓` | Select entry |
| `Delete` | Remove entry |
| `Space` | Play / pause |
| `N` `P` | Next / previous |

### Playlists

| Key | Action |
|-----|--------|
| `↑` `↓` | Select entry |
| `Delete` | Remove entry |
| `Space` | Play / pause |
| `Esc` or `B` | Back |

### Settings

| Key | Action |
|-----|--------|
| `1`–`4` | Appearance / Paths / Monitors / Startup |
| `Esc` | Revert unsaved changes and close |

---

## GPU notes

| Mode | Environment set for the engine |
|------|-------------------------------|
| Default | nothing |
| DRI_PRIME | `DRI_PRIME=<number>` |
| NVIDIA | `__NV_PRIME_RENDER_OFFLOAD=1`, `__GLX_VENDOR_LIBRARY_NAME=nvidia` |

"GL threaded optimisations off" sets `__GL_THREADED_OPTIMIZATIONS=0` in any
mode, which helps with GLFW/OpenGL start-up crashes on some systems. The GPU
variables only work on hybrid graphics, because when a MUX hard-wires the
display to one GPU, no variable can reroute it. NVIDIA is offered whenever its
driver is detected, inside the Flatpak too.

---

## Property types

`bool` → toggle  
`slider` → slider with value readout  
`color` → colour picker (normalised floats; accepts hex and space-separated values)  
`combo` → dropdown  
`text` → static label (HTML reduced to text)  
`group` → section header  
`textinput` → text field  
`file` / `directory` / `scenetexture` → text field with a picker  
*(no type)* → treated as `text`

Properties keep the author's `order`. Unknown types are skipped; one malformed
property does not break the rest.

---

## Wallpaper layer and compositor overrides

On Wayland the engine draws each wallpaper as a layer-shell surface on the
**background** layer, under the namespace `linux-wallpaperengine`, so it sits
below panels, icons and windows. Settings → Paths has a "Wayland layer"
option, but it is **not implemented yet**: the value is saved but not passed to
the engine.

To change how the wallpaper is stacked, use your compositor's own rules and
match the `linux-wallpaperengine` namespace:

- **Hyprland:** `layerrule` with `namespace:linux-wallpaperengine`
  (for example to change blur or animations on the wallpaper layer)
- **Sway / other wlroots compositors:** their layer-shell options for the
  `linux-wallpaperengine` namespace
- **KDE Plasma (KWin):** the wallpaper sits under the desktop, so if Plasma's
  own wallpaper covers it, set Plasma's wallpaper to a plain or transparent one
  and the engine's surface will show through

On X11 the engine draws on the root window instead, so layer rules do not apply.

---

## Troubleshooting

- **A wallpaper does not start** — the status bar names the monitor, and running the engine by hand shows why:
  `flatpak run --command=linux-wallpaperengine io.github.diode701.NyaaPaper --screen-root <output> --bg <workshop-id>`
  (output names: `kscreen-doctor -o`).
- **No sound** — if other audio is playing, check "Don't auto-mute" on the Engine tab. Some web wallpapers also only play sound after you click inside them.
- **Wrong GPU / start-up crash on hybrid graphics** — try DRI_PRIME or NVIDIA, and the GL threaded optimisations toggle.
- Neither the app nor the Flatpak needs `sudo`, since everything lives under `~/.config/nyaa-paper/` and the Flatpak's own folders.

---

## Known issues

- **Presets** (workshop items that only reference another wallpaper) need that wallpaper installed; if it is missing, the engine exits and the status bar says so
- Shadows, light cookies and tube lights are not implemented yet, so a few scenes render blank
- Flatpak Steam needs the manual override above
- Start on login has to be set up by hand in the Flatpak, see [Start on login](#start-on-login)
- Screenshots of web wallpapers are untested in this release

---

## Changelog

See [CHANGELOG.md](CHANGELOG.md) for every release, including the Java app's
history on branch `java`.

---

## Original Java version

The JavaFX app (AUR `nyaa-paper-bin`, pre-compiled JARs) lives on the
[`java`](https://github.com/diode701/nyaapaper/tree/java) branch, with its own
README and changelog. This port keeps its design and fixes the bugs found along
the way: Load last only remembered the last wallpaper per monitor, an empty
library wiped the saved configs and playlists, and a corrupt config crashed the
app on start-up.

---

## Credits

diode701 — design, code, upkeep  
[Almamu](https://github.com/Almamu/linux-wallpaperengine) and contributors — linux-wallpaperengine, the engine that does the actual work  
[Gaiser147](https://github.com/Gaiser147) — text rendering and scene compatibility work the engine fork builds on

---

[GNU AGPLv3](LICENSE.txt)

Meow
