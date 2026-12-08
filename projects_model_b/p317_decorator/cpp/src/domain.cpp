#include "common.hpp"

namespace engine {

i64 Motif::area() const {
    return width * height;
}

i64 Placement::eff_width() const {
    return effective(width, scale);
}

i64 Placement::eff_height() const {
    return effective(height, scale);
}

i64 Placement::area_bps() const {
    return width * height * scale * scale;
}

i64 Panel::area() const {
    return width * height;
}

i64 effective(i64 base, i64 scale) {
    const i64 scaled = (base * scale) / 100;
    return scaled < 1 ? 1 : scaled;
}

bool known_kind(const std::string& kind) {
    return kind == "PATTERN" || kind == "BORDER" || kind == "FRAME" ||
           kind == "ORNAMENT";
}

bool fits(i64 panel_w, i64 panel_h, i64 x, i64 y, i64 eff_w, i64 eff_h) {
    if (x < 0 || y < 0) {
        return false;
    }
    return x + eff_w <= panel_w && y + eff_h <= panel_h;
}

}  // namespace engine
