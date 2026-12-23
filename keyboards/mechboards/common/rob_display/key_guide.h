// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdbool.h>

// Draw to Mechboards' existing surface. The LCD task owns the final flush.
void rwl58_draw_key_guide(bool force);

// Capture switch activity between display frames. Called on the USB half.
void rwl58_key_guide_task(void);
