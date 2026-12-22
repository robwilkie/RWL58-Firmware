// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

#include <stdbool.h>

// The LCD task owns the surface and flushes it only if this page changed.
bool rwl58_draw_dashboard(bool force);
