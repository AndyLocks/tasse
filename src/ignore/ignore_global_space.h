/*
 * SPDX-FileCopyrightText: 2026 Illia <jandylokc@gmail.com>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "ignore.h"

extern void ignore_global_set(const IgnoreSpace *space);
extern IgnoreSpace *ignore_global_get();
