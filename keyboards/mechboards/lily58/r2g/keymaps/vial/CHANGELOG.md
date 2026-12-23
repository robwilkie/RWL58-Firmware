# RWL58 changelog

## 2.0.0

### Added

- Personalised factory keymap, encoders, editable cut macro and Vial RGB defaults.
- Automatic display assignment based on the USB-connected half.
- Live Caps Lock and modifier indicators, contextual layer guides and a miniature keyboard with keypress fade effects.
- Redesigned dashboard with four highlighted layer numbers, compact large WPM digits and a scrolling typing graph.
- Eight-second rotating session statistics: peak WPM, physical key presses and uptime.
- RGB inactivity dimming and native five-minute RGB timeout.

### Changed

- Improved LCD brightness recovery following USB suspend, retaining 2.5-minute dimming and five-minute panel timeout.
- Dashboard rendering updates changed regions and skips transfers when the dashboard is static.
- Removed obsolete wedding countdown source, graphics and custom HID handler, plus unused display functions and commented-out code.
- Preserved Vial, native split communication and shared Mechboards display functionality.

### Known limitations

- Intermittent secondary LCD flicker is unresolved and deferred.
- Session statistics reset at restart; mirrored key counts and WPM are estimates rather than certified measurements.
- Fresh firmware builds can reset Vial settings to the compiled defaults. Keep a layout backup.

### Validation

QMK MSYS compilation and testing on both Lily58 controllers reported successful by the maintainer during development and after cleanup. Simulated checks covered both USB orientations, display geometry, key transitions, timer rollover and brightness recovery. These are not exhaustive automated hardware tests.

## Previous firmware

The earlier custom firmware included the wedding countdown and the Windows RWL58 Keyboard Companion. That implementation is preserved in Git history. The 2.0.0 firmware does not need the companion app.
