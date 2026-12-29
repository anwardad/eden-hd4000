// SPDX-FileCopyrightText: Copyright 2026 Eden Emulator Project
// SPDX-License-Identifier: GPL-3.0-or-later

/* This file is part of the dynarmic project.
 * Copyright (c) 2023 MerryMage
 * SPDX-License-Identifier: 0BSD
 */

#include "dynarmic/backend/x64/verbose_debugging_output.h"

#include <cstdio>

#include "dynarmic/backend/x64/hostloc.h"

namespace Dynarmic::Backend::X64 {

void PrintVerboseDebuggingOutputLine(RegisterData& reg_data, HostLoc hostloc, size_t inst_index, size_t bitsize) {
    std::printf("dynarmic debug: %05zu = ", inst_index);

    Vector value = [&]() -> Vector {
        if (HostLocIsGPR(hostloc)) {
            return {reg_data.gprs[HostLocToReg64(hostloc).getIdx()], 0};
        } else if (HostLocIsXMM(hostloc)) {
            return reg_data.xmms[HostLocToXmm(hostloc).getIdx()];
        } else if (HostLocIsSpill(hostloc)) {
            return (*reg_data.spill)[size_t(hostloc) - size_t(HostLoc::FirstSpill)];
        } else {
            std::printf("invalid hostloc! ");
            return {0, 0};
        }
    }();

    switch (bitsize) {
    case 8:
        std::printf("%02llx", static_cast<unsigned long long>(value[0] & 0xff));
        break;
    case 16:
        std::printf("%04llx", static_cast<unsigned long long>(value[0] & 0xffff));
        break;
    case 32:
        std::printf("%08llx", static_cast<unsigned long long>(value[0] & 0xffffffff));
        break;
    case 64:
        std::printf("%016llx", static_cast<unsigned long long>(value[0]));
        break;
    case 128:
        std::printf("%016llx%016llx", static_cast<unsigned long long>(value[1]), static_cast<unsigned long long>(value[0]));
        break;
    default:
        std::printf("invalid bitsize!");
        break;
    }

    std::putchar('\n');
}

}  // namespace Dynarmic::Backend::X64
