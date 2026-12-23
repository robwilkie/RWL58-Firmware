# RWL58 Firmware Roadmap

Last reviewed: 23 December 2026.

Current stable release: [v2.0.0](https://github.com/robwilkie/RWL58-Firmware/releases/tag/rwl58-v2.0.0).

This is a planning document, not a delivery commitment. Development is paused while v2.0.0 is evaluated in everyday use. No work has started on v2.1.0.

## Design principles

- Keep core functionality entirely in firmware, independent of Windows and any companion application.
- Preserve Vial compatibility, existing key assignments, encoder behaviour and automatic display swapping.
- Prefer existing QMK split synchronisation over custom transport protocols where practical.
- Keep display rendering modular, responsive and readable on the 135 x 240 LCDs.
- Develop and test in small increments on feature branches, with known-good UF2 and Vial backups.
- Avoid collecting text, keypress sequences or sending typing statistics to another device by default.

## v2.1.0 - Typing insights and refinement

### Priority features

- **Left/right hand usage:** Count physical switch presses on each physical half and show a percentage split, regardless of which half has the host USB connection. Use the existing rotating statistics area or a dedicated statistics view if it fits better. Handle zero presses and counter rollover.
- **Typing heatmap:** Build on the existing miniature keyboard artwork to display relative per-switch usage over the current session. Keep the live keypress animation available; investigate whether the heatmap works best as an alternate page or an alternate rendering of the miniature keyboard. Use a readable colour scale and reset options.
- **Shared statistics foundation:** Investigate a single firmware-side statistics module for hand counts, per-switch totals and related metrics. Confirm the actual matrix mapping and avoid counting a held key twice. Use RAM-based aggregate counters initially; do not log key order or text. Reuse the existing mirrored matrix where appropriate, but account for short transitions that may be missed and validate both USB orientations.

The heatmap and hand-balance statistics are the highest-priority additions. Prototype these first, preserving the existing dashboard and live guide as defaults until the new design is tested.

### Additional candidates

- Average WPM during active typing, active typing duration, longest typing session and most frequently pressed physical switch.
- Improved contextual layer visualisation that reflects current Vial assignments where practical rather than depending on fixed labels.
- Configurable LCD and RGB idle dimming and timeout settings, retaining the current defaults.
- Investigate occasional secondary LCD flicker. The symptom follows the secondary role; the cause is not established. Lower priority if it remains unobtrusive.

## v2.2.0 - Display customisation

- Selectable display pages, with assignable controls that do not replace existing encoder behaviour by default.
- A full statistics or heatmap page if the v2.1.0 layout warrants it.
- Display colour themes and layout refinements.
- Optional persistent aggregate statistics with explicit reset, a flash-write budget and power-loss-safe storage design. Session-only operation remains available.
- Optional firmware-only focus/Pomodoro timer.
- Optional short boot animation, only if it does not delay normal keyboard use.

## v3.0.0 - Optional connected keyboard

Revisit the Windows companion only if there is a genuine need for external data. Keep it optional: all normal keyboard and display functions must continue to work without it.

Possible integrations include generic status panels, system monitoring and notifications. Specific services and infrastructure are intentionally outside the scope of this public roadmap.

Before implementing external integrations, design and document a small versioned protocol that coexists with Vial, validates messages, separates incoming data from LCD rendering and handles disconnects gracefully. Do not revive the old wedding-specific HID command as the basis for a general protocol.

## Release acceptance checklist

- [ ] Compile successfully using the established QMK MSYS target.
- [ ] Test both halves running the same firmware and both host USB orientations.
- [ ] Confirm keymap, macros, encoders, Vial configuration and RGB defaults still work.
- [ ] Verify statistics against controlled left/right keypress tests, including holds and simultaneous keys.
- [ ] Verify display legibility, responsiveness, idle dimming and sleep/wake.
- [ ] Update README and changelog; preserve a local UF2 and Vial configuration backup.
- [ ] Merge the tested work, create a new release tag and publish the matching UF2.

## Starting the next development session

Synchronise the stable local branch with GitHub, review the current source and the roadmap, and agree the smallest testable first step. Do not modify or retag the released v2.0.0 firmware.
