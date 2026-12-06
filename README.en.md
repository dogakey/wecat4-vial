# GUTS WECAT4 Vial Firmware

[한국어](README.md) | **English**

Unofficial QMK/Vial firmware for GUTS WECAT4 (WB32FQ95, 44-key, Wired/Bluetooth/2.4G).
With this you can customize key layouts/layers/macros/tap dance/combo/lightings directly
in [Vial](https://get.vial.today/). Changes saved to hardware.

> **Beta** - Wired/Bluetooth/Vial verified on real hardware, features marked `⚠️` (e.g.
> 2.4G/battery/charge indicator) have not been tested. Verify list: [docs/VERIFY.md](docs/VERIFY.md)

> [!WARNING]
>
> - This is not official and/or endorsed by the manufacturer/seller. GPL-2.0 as-is, liability falls under the user.
> - There is no public stock firmware file. To go back to the stock firmware, you need to request the original file from the seller.
> - Firmware flashing deletes existing keybinds. If you were using VIA, back it up first.

## Features

| Feature | Status |
|---|---|
| Vial live keybind configuration (8-layer, macros, tap dance, combo, key overrides, Caps Word, lighting) | ✅ |
| Wired (USB) | ✅ |
| Bluetooth 3-channel (1-3), 3 seconds = new pairing | ✅ |
| 2.4G dongle | ⚠️ (untested) |
| Battery charge status/level indicator, power saving mode, 3 second press for factory reset | ⚠️ (untested) |
| Backlight off after 5 minutes of inactivity (except `dogakey34` wired), sleep after 30 minutes of inactivity (wireless) | ⚠️ (untested) |
| Lighting off when computer sleeps or cable is unplugged | ⚠️ (untested) |

Wireless depends on the manufacturer's published wireless libraries. See [NOTICE.md](NOTICE.md).

## Three versions

| | `vial` (standard) | `dogakey` | `dogakey34` (34-key) |
|---|---|---|---|
| For | Close to the stock firmware | Users who want the E/K key and status emphasis | Users of a 34-key layout with home-row mods |
| Vial/Wireless/RAINBOW | same | same | same |
| Key layouts | same as original firmware | only the E/K(한영) key position differs - see below | 34-key layout (layers 0-6) |
| E/K key | - | ✅ (⚠️ untested) | ✅ (thumb E/K, type while held, long-press cancel (Windows/Linux), double tap = Korean) |
| Status Emphasis | - | ✅ | ✅ |
| Blink on lang change | - | ✅ | - |
| Anti-chattering (debounce) | standard defer 5ms | eager 30ms - input on press, filters jitter within 30ms | eager 40ms |

### dogakey features

**E/K (한영) key** - tap to switch language, hold to transiently switch language (e.g., hold down to type an English word while in Korean mode, then release to return to Korean).

| Mode | E/K key location | Keycode | Displaced Key |
|---|---|---|---|
| macOS | where capslock is | capslock 100ms (turn on "Use the Caps Lock key to switch to and from ABC" in macOS input source settings) | actual capslock is now in the function layer, same location |
| Windows | right alt | E/K (Lang1) | right alt (no replacement) |

- While E/K is held, the letters (A-Z) are highlighted in green. On a tap, the language-switch blink below plays on release.
- If E/K is released while another key pressed after it is still held (a fast roll), it is treated as a tap - that key is typed in the new language and the switch stays.
- Vial custom key `HAN/ENG` (E/K) can be moved to another location. To restore its functionality to the original layout, replace it with its original key (capslock or right alt).

**Status Emphasis** - While a momentary layer or Shift/Ctrl/Win(Cmd) is held, keys which are
available in that layer are lit and the other keys are turned off. This visualizes key availability.
If the key is moved in Vial, a reflash is not required - it updates automatically.

| Held key | Lit up keys | Color |
|---|---|---|
| Fn(MO2) | keys assigned in that layer | violet |
| MO3 | keys assigned in that layer | purple |
| MO4 and above | keys assigned in that layer | pink |
| Windows mode - Ctrl | A C V X Z Y S F N T W R P O H Tab ← → | Red |
| Windows mode - Win | D E L R I S V Tab ← → ↑ ↓ | White |
| Windows mode - Alt | Tab F4 ← → | Teal (⚠️ untested) |
| macOS mode - command | A C V X Z S F N T W R P Q H M , \` Space Tab ← → | Red |
| macOS mode - control | Terminal/text editing(B D S C Z L R A E U K W P N ← → ↑ Tab) | White |
| macOS mode - option | Backspace ← → | Teal (⚠️ untested) |
| Shift | keys which have a shifted layer whose value is different from its unshifted layer | orange-ish yellow (주황빛 노랑) |

The keyboard does not know the host's operating system. The shortcuts are read off of the mode which
is selected. Primary shortcuts are red (Windows Ctrl, macOS command), and Secondary auxiliary shortcuts
are white (Windows Win, macOS control). Several keys held together are processed in the order of
layer -> red -> white -> teal -> Shift, where a left layer overrides the right layer.
← → F4 are on the Fn layer, so on the base layer only Backspace (macOS) / Tab (Windows) light up for Alt.
The emphasis is lit up using the current brightness setting. (Fn shortcut to adjust lighting levels is reflected live)

**Blink on lang change** - Press a key which changes the input language, and the entire keyboard
fades smoothly into green, a light sky blue band goes through the keyboard left to right, displacing
the green, and it returns to its original lighting (~1.5 seconds). It is distinctly visible without
the need to look down on the keyboard - your eyes can remain on-screen.

- Keys which trigger the effect: capslock, right alt, Lang1(E/K), Lang2(Hanja), JIS かな・変換・無変換.
  macOS according to capslock, Windows according to Microsoft IME, JIS keys assume their original purpose.
- The keyboard is IME-stateless - it only knows that *a language key was pressed*. This does not affect the keycodes.
- Right option in macOS also triggers this. Win+Space, control+space, or Shift independently in Chinese IMEs are not supported, as they are already occupied by other roles.
- `is_lang_switch()` in `keymaps/dogakey/highlight.c` sets which keys should trigger this, and
  the color and/or duration settings can be set by the constants in the file such as `FLASH_*` or `SWEEP_*`.
- The blink follows the keyboard's brightness. If lighting is off, this is disabled as well.
- Battery/charge/Bluetooth lighting overrides this.

**Anti-chattering (eager debounce 30ms)** - Mechanical switches suffer from chattering (double input)
at the end of its life or when the contacts have been contaminated. The standard filters this
only within 5ms, but this version takes into account 30ms of margin. Chattering keys can be used
as normal for the most part.

- Press is processed instantly and only the identical key is ignored for 30ms, so input delay is close to zero.
- Each key runs its own clock - this does not affect other switches.
- Cost: pressing the same key again within 30ms of its release is held back (at most about 16 keypresses per second). Normal human repetition is 7-12 per second, so it is rarely hit.
- Certain game actions which depend on key release (negative edge) may be delayed up to 30ms.
  If this is problematic for you, rebuild with `DEBOUNCE` in `keymaps/dogakey/config.h` set to
  25-28 (20 keypresses per second @ 25ms). The 30ms figure was derived from various switches -
  lowering it may cause chattering.

## Stock key layout

Layer 0 (Windows) and Layer 1 (macOS) are stock. **Fn** is the centermost key in the bottommost
row, between the two spaces. Fn combinations are in Layer 2.

| Fn + Key | Action | Fn + Key | Action |
|---|---|---|---|
| Tab | Esc | Q-P | 1-0 |
| Backspace | Battery remaining (Q-P, 10%p per step, yellow in wired) | Enter | Power saving mode (wireless) / Turn off lighting (wired) |
| A S D | Bluetooth 1 2 3 | F | 2.4G |
| K L | `-` `=` | `/` | `` ` `` |
| `.` / App / right alt / right control | ↑ / ↓ / ← / → | Right Space | Charge status (red - charging, green - charged) |
| Z | Change lighting effect | X/C | Lighting speed -/+ |
| B/M | Color -/+ | N/H | Brightness -/+ |
| J/G | Saturation -/+ | Win | Win lock |
| left control for three seconds | factory reset | right shift | Windows ↔ macOS mode toggle |

**Windows / macOS mode** - Fn + right shift toggles the base layer between Layer 0 (Windows) and Layer 1 (macOS). For one second after the switch, all other lights are switched off, and either
**W** (Windows) or **M** (macOS) is illuminated in white. The mode setting persists after power off,
and the default after a reflash or factory reset is Windows mode.

While Fn is held, the current mode's key (W/M) flashes 2 times per second to indicate the current
mode (⚠️ untested). The two layers are independent, Layer 1 modification only affects macOS mode.
For example, the Alt key and Win key can be swapped in only the macOS mode.

Layers 3-7 are empty. Customize in Vial as you see fit.

### Vial-specific keys

In the **User** tab in Vial. Use in whatever position.

| Name | Action |
|---|---|
| BT1/BT2/BT3 | Bluetooth channel switch. Press for three seconds to enter pairing mode. |
| 2.4G | Start new pairing (retries for 60 seconds, stops on successful connection) |
| BAT | Show remaining battery charge |
| CHRG | Show charging status |
| SLEEP | Power saving mode |
| RESET | Press for three seconds to factory reset |
| RAINBOW | Switch lighting to rainbow effect (Cycle Left/Right) |
| WIN/MAC | Toggle Windows↔macOS mode (also in wired-only build) |
| HAN/ENG | E/K key (dogakey-only, see above) |

BT4/BT5/USB keys are unused (Bluetooth has only three channels, and USB is selected by a switch on the side).

## 34-key version (dogakey34)

> This is not official and/or endorsed by the manufacturer/seller. GPL-2.0 as-is, liability falls under the user.

A keymap for using the WECAT4 as a 34-key board (3 rows of 10 + 4 thumbs). Numbers, symbols and editing are reached by thumb layers, and modifiers live on the home row. Keys outside the 34 stay in their stock places, so you can still use them.

**Four thumb keys** (bottom row center, left to right)

| Key | Tap | Hold |
|---|---|---|
| Delete word | Delete one word (macOS Option+Backspace, Windows/Linux Ctrl+Backspace). Tap then hold to repeat | Edit layer (4) after 220 ms |
| THUMB | One symbol (one-shot; layer 3 on macOS, 6 on Windows) | Number layer (2) at once |
| Space | Space | Repeats Space (no delay) |
| Han/Eng | Switch input language. Double tap within 350 ms = set to Korean | Type in the other language while held. Held alone: on Windows/Linux, `>= 250 ms` cancels the switch; on macOS, `>= 220 ms` passes raw CapsLock through (`>= 440 ms` marks intentional CapsLock; macOS itself latches CapsLock at ~0.7 s) |

- Hold Delete word and THUMB together for the function layer (5), in either order.
- Keys pressed while a thumb key is still being decided are queued and sent in order, so nothing gets reordered.

**Home-row mods** - hold for the modifier, tap for the letter.

| Left hand | Right hand |
|---|---|
| `A` Ctrl · `S` Alt · `D` Gui · `F` Shift · `Z` Shift · `/` Shift | `J` Shift · `K` Gui · `L` Alt · `Enter` Ctrl · `M` Shift |

- Tapping term is 220 ms. Same-hand rolls stay letters (chordal hold). Flow tap, which forces a home-row key pressed right after another key to be a letter, is off (0 ms) by default.
- In Korean typing, double consonants (ㅆ, ㄸ, ...) are often typed with the right-hand `J` Shift right after a right-hand vowel. With flow tap on, that Shift turns into a letter `j`, so fast typing can turn "왔다" into "와ㅓㅅ다". That is why flow tap is off. If home-row keys start acting as Ctrl, Alt or Cmd while you type English quickly, raise flow tap to about 30-60 ms in Vial's QMK Settings.
- Tapping term and flow tap can be changed in Vial's QMK Settings. These defaults are written only on first flash or after a reset.

**macOS / Windows mode** - switch with `B` (macOS) / `N` (Windows) on the function layer. Kept after power off.

| | macOS (layer 0) | Windows/Linux (layer 1) |
|---|---|---|
| Han/Eng | CapsLock for 100 ms (turn on "Use the Caps Lock key to switch to and from ABC" in System Settings → Keyboard → Input Sources) | Han/Eng key (Lang1) |
| `L` hold | Right Option | Left Alt (a lone right Alt switches language in the Windows Korean IME) |
| `Enter` hold | Right Ctrl | Left Ctrl (Linux kr104 maps right Ctrl to Hanja) |
| Symbol one-shot | Layer 3 | Layer 6 (Ctrl+Z/X/C/V/Y on the bottom row) |

**Lighting** - only keys usable in the held state stay lit. Colors follow the current brightness.

| State | Lit keys | Color |
|---|---|---|
| Number layer | keys on that layer | deep yellow |
| Symbol layer | keys on that layer | apricot |
| Edit layer | keys on that layer | red |
| Function layer | keys on that layer | deep orange |
| Cmd / Win / Ctrl held | common shortcuts on that OS | blue-grey / blue / teal |
| Alt (Option) held | word move/delete, window switch | green |
| Shift held | keys whose output changes with Shift | pink |
| 2+ modifiers held | intersection of held modifiers' lists | lime green |
| Han/Eng | that key grey when idle, white while held | |
| Caps Lock on | `KC_CAPS` and Han/Eng keys | bright white (min brightness 128) |

- `Enter` is included in the Ctrl, Cmd, Alt (Option), and Shift highlight lists (not Win).
- The default rainbow flow effect (`Cycle Left/Right`) flows left-to-right in Windows/Linux mode and right-to-left in macOS mode.
- With no layer open, the Delete word key is a faint red, white while pressed.
- Brightness keys adjust in ~25% proportional steps down to a minimum of `1` (use the RGB toggle key to turn lighting off). Highlight scaling uses ceiling division so non-zero channels stay at least `1` whenever `v > 0`.
- Before flushing the 47 LEDs, if total R+G+B exceeds the USB current budget cap `(USB_BUDGET_MA - NON_LED_MA) * LED_MARGIN_PCT / 100 * 255 / MA_PER_CH255`, the whole frame is scaled down uniformly.
- **macOS Hangul/English behavior**: from Korean, pressing the key switches to English immediately, and releasing it after typing English while holding returns to Korean. From English, a tap switches to Korean and typing while holding stays in English. Double-tapping within 350 ms while macOS is in Korean re-syncs the keyboard's Hangul/English state to Korean (the keyboard cannot read macOS's input source). Holding the key alone for 220 ms or more passes raw CapsLock through (`>= 440 ms` marks an intentional CapsLock; macOS itself latches CapsLock after about 0.7 s). CapsLock signals are spaced at least 220 ms apart so macOS does not drop them.
- On macOS, if host Caps Lock remains lit 500 ms after the last Han/Eng activity and was not turned on by an intentional long hold (`>= 440 ms`), it is cleared automatically once per burst.
- When wired (USB), the lighting stays on without input; it turns off when the computer sleeps.
- This version has no language-switch flash.
- Debounce is eager 40 ms. This version also filters the `M` key once more (a re-press within 60 ms of release is ignored).

#### Layer 0 (macOS) / Layer 1 (Windows) base
| Row | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | Tab | Q | W | E | R | T | Y | U | I | O | P | Backspace |
| 1 | Caps | A (Ctrl) | S (Alt) | D (Gui) | F (Shift) | G | H | J (Shift) | K (Gui) | L (Alt) | Enter (Ctrl) |  |
| 2 | Shift | / (Shift) | Z (Shift) | X | C | V | B | N | M (Shift) | , | . | Shift |
| 3 | Ctrl | Gui | Alt | Del word/Edit | THUMB | Space | Han/Eng | App | Ctrl |  |  |  |

#### Layer 2: Numbers (hold THUMB)
| Row | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | ` | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 0 | - |
| 1 | Esc | Shift | Alt | Gui | Ctrl | ` | - | = | [ | ] | \\ |  |
| 2 | Shift | / | ( | ) | _ | + | : | ; | ' | , | . |  |
| 3 |  |  |  |  |  |  |  |  |  |  |  |  |

#### Layer 3: Symbol one-shot, macOS (tap THUMB)
| Row | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 | ~ | ! | @ | # | $ | % | ^ | & | * | ( | ) | _ |
| 1 |  | ? | : | " | ' | ~ | _ | + | { | } | \| |  |
| 2 |  | ? |  |  |  |  |  | : | " | < | > |  |
| 3 |  |  |  |  |  |  | Cancel one-shot |  |  |  |  |  |

#### Layer 6: Symbol one-shot, Windows (tap THUMB)
| Row | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 |  | ! | @ | # | $ | % | ^ | & | * | ( | ) |  |
| 1 |  |  |  |  |  | ~ | _ | + | { | } | \| |  |
| 2 |  | ? | Ctrl+Z | Ctrl+X | Ctrl+C | Ctrl+V | Ctrl+Y | : | " | < | > |  |
| 3 |  |  |  | Cancel one-shot |  |  |  |  |  |  |  |  |

#### Layer 4: Edit/navigation (hold Delete word 220 ms)
| Row | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 |  | Esc |  | ↑ |  |  | Home | PgUp |  |  |  |  |
| 1 |  | Tab | ← | ↓ | → |  | End | PgDn |  |  |  |  |
| 2 |  |  | Shift+Tab |  |  |  |  | Backspace | Delete | ← | → |  |
| 3 |  |  |  |  |  |  |  |  |  |  |  |  |

#### Layer 5: Function/settings (THUMB + Delete word together)
| Row | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 0 |  | F1 | F2 | F3 | F4 | F5 | F6 | F7 | F8 | F9 | F10 |  |
| 1 | Battery | BT1 | BT2 | BT3 | 2.4G | F11 | F12 | Play/Pause | Vol- | Vol+ | Caps |  |
| 2 |  | Light mode | Bootloader | Light on/off | Bright- | Bright+ | macOS mode | Windows mode | Mute | Prev | Next |  |
| 3 |  |  |  |  |  |  |  |  |  |  |  |  |

## Wireless instructions

- Select the connection type using the switch on the side (BT / wired / 2.4G). Plugging in the cable does not automatically switch the mode.
- **First Bluetooth connection** - Set switch to BT, press Fn + A(or S/D) for three seconds. When the key blinks rapidly, look for `WECAT4 BT1` or `-BT2/BT3` on the host.
- **Change host** - Tap Fn + A/S/D. Avoid long-press - each 3-second press creates a new pairing. If you need to pair again, remove the old `WECAT4` entry on the host first.
- **Connection indicator** - While attempting to connect, the applicable key of A/S/D blinks. If connection fails after 10 seconds, the entire keyboard blinks in dark red. If it stays unconnected with no key pressed for 30 seconds, it sleeps (any key wakes it and retries; it does not sleep during new pairing). On connection success, the corresponding key turns on for one second, then the keyboard returns to its normal lighting.
- **See current channel** - When in wireless, hold Fn(or momentary Layer 2 or higher), one of A/S/D/F will blink in the channel's color (A - red, S - green, D - blue, F - teal). This follows the key location set using Vial.
- **First 2.4G connection** - Move the switch to 2.4G and press Fn+F once. It will start pairing immediately, and will start blinking. It retries every 1.5 seconds for 60 seconds, and stops when it succeeds. **Plug in the dongle while the keyboard is blinking.** (replug if you have already had it plugged in)
- Press again to start a new pairing. Once paired, move the switch to 2.4G to automatically connect. Dongle appears to the host in its stock firmware name (`Hangsheng` / `TH40 PRO-2.4G  Dongle`) This has not been tested with this specific release (⚠️).
- **Low battery alert** - When in wireless and the battery charge is at most 20%, the Fn key blinks in red.
- **Battery level is only read in wireless mode.** In wired mode, Fn + Backspace blinks Q-P in yellow instead of showing the level.
- **The keyboard only charges in wired mode.** When the switch is in BT/2.4G, the keyboard does not charge regardless of whether it is plugged in.

## Change keybinds with Vial

1. Set the switch to wired mode, and connect to a host with USB. Vial only runs over USB.
2. Use the [Vial app](https://get.vial.today/) or [vial.rocks](https://vial.rocks/) in Chrome/Edge. Keyboard definition is in hardware; you do not need to prepare a definitions file.
3. Click the key you want to change, then pick the new key from the list below. It is saved to the keyboard immediately.
4. If a security notice pops up, hold **Tab+Backspace** to unlock.

## Flash the firmware

From [Releases](https://github.com/dogakey/wecat4-vial/releases), download `gats_wecat4_vial.bin` (standard), `gats_wecat4_dogakey.bin` (dogakey) or `gats_wecat4_dogakey34.bin` (34-key). If you do not use it wireless, `gats_wecat4_vial_wired.bin` also works. Check the sha256 hash listed on [Releases](https://github.com/dogakey/wecat4-vial/releases) to validate file integrity.

**Enter bootloader**: Unplug the cable. Set the switch to wired. **While tab is pressed, plug it in.** The keyboard will appear as `342D:DFA0`(WB Device in DFU Mode). This is the same access method as the stock firmware. This will reset your existing keybinds.

**Flashing tool**: `wb32-dfu-updater_cli` from [wb32-dfu-updater](https://github.com/WestberryTech/wb32-dfu-updater). It is installed together with [QMK MSYS](https://msys.qmk.fm/) (Windows) or the QMK CLI (macOS/Linux).

```bash
wb32-dfu-updater_cli -s 0x08000000 -D gats_wecat4_vial.bin
```

Once it is finished, replug or restart with `wb32-dfu-updater_cli -R`.
If Windows fails to find the device, use [Zadig](https://zadig.akeo.ie/) to install the WinUSB driver to `342D:DFA0`.

## Build from source

[vial-qmk](https://github.com/vial-kb/vial-qmk) and QMK build environment required. Verified vial-qmk commit is `dd43959ae5c08d8a28d38a1acf7b04e86b14a344`.

```bash
git clone https://github.com/vial-kb/vial-qmk.git
git -C vial-qmk checkout dd43959ae5c08d8a28d38a1acf7b04e86b14a344
git -C vial-qmk submodule update --init --recursive
QMK_HOME=$PWD/vial-qmk ./scripts/build.sh vial
```

- `scripts/build.sh vial`: wireless included. `scripts/fetch_libmodule.sh` downloads the manufacturer's wireless library from the manufacturer's repository and checks its sha256 before the build.
- `scripts/build.sh dogakey`: dogakey version with wireless (status emphasis, language-switch blink, eager debounce).
- `scripts/build.sh dogakey34`: 34-key version with wireless (home-row mods, thumb keys, status emphasis).
- `scripts/build.sh vial_wired`: wired-only. No manufacturer binaries, only GPL sources used in build.
- Artifacts output to `build/`.
- Wireless diagnostics build: `scripts/build.sh vial -e WECAT4_DIAG=yes`. Keeps USB alive even during wireless, and can be interfaced via raw HID `0xD1`.


## Hardware Information

| Key | Value |
|---|---|
| MCU | WB32FQ95RCT6(Cortex-M3), external 12MHz crystal |
| Matrix | 4×12, ROW2COL. Columns `C0 C1 C2 C3 A6 B10 B11 B12 B13 B14 A10 C6`, Rows `A2 A3 A4 C13` |
| LED | WS2812 x47(B15), Power control A5/A9 |
| Wireless chip connections | UART3 C10(TX)/C11(RX) |
| Mode switch | C14/C15(pull-up) |
| USB | VID `0x342D`, PID `0xE47E` (identical to stock firmware) |


## Changelog

### v0.1.10-beta (`dogakey34`)
- Light the Han/Eng key bright white alongside `KC_CAPS` while host Caps Lock is active, with a minimum brightness floor of `128`.
- Reverse rainbow flow (`Cycle Left/Right`) to right-to-left in macOS mode (Layer 0); Windows/Linux mode keeps left-to-right.

## License

GPL-2.0-or-later ([LICENSE](LICENSE)). Original copyright holders and third-party components are listed in [NOTICE.md](NOTICE.md) (Korean).

---

*Human-translated by contributor - [@themrsung](https://github.com/themrsung)*
