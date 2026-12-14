// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdbool.h>

// Draw to Mechboards' existing surface. The LCD task owns the final flush.
void rwl58_draw_key_guide(bool force);
