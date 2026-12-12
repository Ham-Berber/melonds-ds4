// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <algorithm>
#include <cmath>
#include <utility>

namespace MelonDsDs {
    struct TouchPadSample {
        bool contact, pressure;
        int x, y, height;

        // The pad covers the DS digitizer independently of screen layout or render scale.
        std::pair<int, int> Position(unsigned rotation) const noexcept {
            int u = x, v = y;
            if (height > 0) {
                const double width = height * (rotation % 2 ? 0.75 : 4.0 / 3.0);
                u = static_cast<int>(std::round(u * 1920.0 / width));
            }
            switch (rotation) {
                case 1: v = u; u = -y; break;
                case 2: u = -u; v = -y; break;
                case 3: v = -u; u = y; break;
            }
            return {((std::clamp(u, -32767, 32767) + 32767) * 255 + 32767) / 65534,
                    ((std::clamp(v, -32767, 32767) + 32767) * 191 + 32767) / 65534};
        }
    };
}
