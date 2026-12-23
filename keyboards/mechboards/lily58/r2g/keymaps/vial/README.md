# RWL58 Firmware

Personal Vial/QMK firmware for the Mechboards Lily58 Pro R2G (RP2040), with two 135 x 240 colour LCDs, rotary encoders and RGB matrix lighting.

Current release: **2.0.0**. Firmware release tag: `rwl58-v2.0.0`.

Based on [Mechboards' Vial-QMK fork](https://github.com/MechboardsLTD/vial-qmk). The RWL58 features are specific to the Vial keymap; shared keyboard drivers and stock display support are retained.

## Everyday use

The USB-connected half shows the live key guide. The other half shows the typing dashboard. Either half can host the USB connection; move the host cable with the keyboard disconnected.

- **Key guide:** Caps Lock state, live modifiers, miniature keyboard with individual key illumination and a short release fade, and contextual guides for the higher layers.
- **Dashboard:** Four numbered layer indicators, live WPM, scrolling typing graph and session statistics. The footer rotates every eight seconds between peak WPM, physical key presses and uptime.
- **Lighting:** Personalised cyan-to-purple Gradient Up Down defaults.
- **Independent operation:** No companion app or Windows-specific software required. Vial remains available for editing saved key assignments, macros and lighting.

### Factory layout

| Display layer | QMK index | Purpose |
| --- | --- | --- |
| 1 | 0 | Base typing and media controls |
| 2 | 1 | Navigation (left thumb layer key) |
| 3 | 2 | Function keys and symbols (right thumb layer key) |
| 4 | 3 | Caps Lock (both layer keys, then left Shift) |

The encoders adjust volume and change tracks. Their push buttons mute and play/pause on the base layer. Macro 0 on the function layer performs Ctrl+X.

## Power management

| Inactivity | LCD | RGB |
| --- | --- | --- |
| Active | Configured brightness | Configured brightness |
| 2 min 30 sec | About half level | About quarter level |
| 5 min | Panel off | Off |
| Activity resumes | Restored | Restored |

Temporary dimming does not deliberately write settings to EEPROM. QMK handles split synchronisation, panel timeout and RGB timeout. An LCD wake hook defers brightness recovery to the ordinary display task.

## Source map

Paths below are relative to the repository root.

| Path | Responsibility |
| --- | --- |
| `keyboards/mechboards/common/display_lcd.c` | Quantum Painter initialisation, display routing, refresh and LCD power management |
| `keyboards/mechboards/common/rob_display/key_guide.c` | Host-side Caps Lock, modifiers, layer hints and physical key animation |
| `keyboards/mechboards/common/rob_display/dashboard.c` | Secondary-side layer indicators, WPM, graph and session statistics |
| `keyboards/mechboards/lily58/r2g/keymaps/vial/keymap.c` | Factory layout, encoders, macro initialisation, RGB dimming |
| `keyboards/mechboards/lily58/r2g/keymaps/vial/config.h` | Vial identity, RGB defaults and RGB idle timings |
| `keyboards/mechboards/lily58/r2g/config.h` | Board configuration and LCD timeout |
| `keyboards/mechboards/lily58/r2g/rules.mk` | Board sources and RWL58 Vial-only feature flag |

Both display modules render into the existing RAM surface; the LCD task owns the final transfer. Existing QMK split state carries layers, WPM, activity and mirrored matrix information. No new custom split RPC or wedding HID command is required.

## Build and flash (Windows)

1. Export the current layout from Vial to a `.vil` backup and keep a known-good UF2.
2. Open QMK MSYS and run:

   ```sh
   cd ~/vial-qmk
   qmk compile -kb mechboards/lily58/r2g -km vial
   ```

3. Confirm the build succeeds. The UF2 is `mechboards_lily58_r2g_vial.uf2` in the repository root.
4. Use the established Lily58 RP2040 bootloader procedure to flash the **same** UF2 to both controllers. Disconnect host USB power before changing the inter-half connection.
5. Reassemble the split connection and test typing, Vial, both USB orientations, displays, idle dimming and sleep/resume.

A fresh Vial build or invalid EEPROM may restore the compiled factory layout, macro and RGB defaults. Existing saved edits can be restored from the `.vil` backup if necessary. Flashing is not a guarantee that every user setting will survive a build ID change.

## Known limitations

- Occasional brief flicker on the secondary display follows the secondary role. The cause is unconfirmed; this is a deferred issue.
- Statistics are held in RAM and reset on restart. Key totals count observed physical switch presses, including modifiers and encoder buttons, not characters or Windows key-repeat events. Extremely short mirrored transitions can be missed.
- Peak WPM is QMK's highest sampled estimate, not a validated typing-test result.
- Uptime is based on the controller timer, not wall-clock time; time spent in deeper sleep depends on timer behaviour.
- Layer guides show selected physical positions and supported key names. Arbitrary Vial remapping may require guide updates.

See [CHANGELOG.md](CHANGELOG.md) for release history.
