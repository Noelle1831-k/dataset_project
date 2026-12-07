#include "common.hpp"

using namespace std;

namespace engine {

const vector<string> STYLES = {"classic", "modern", "artistic"};
const vector<string> EFFECTS = {"none", "shadow", "vignette"};

bool contains_name(const vector<string>& names, const string& value) {
    return find(names.begin(), names.end(), value) != names.end();
}

i64 style_bonus(const string& style) {
    if (style == "classic") return 100;
    if (style == "modern") return 200;
    if (style == "artistic") return 300;
    return 0;
}

i64 effect_bonus(const string& effect) {
    if (effect == "shadow") return 50;
    if (effect == "vignette") return 75;
    return 0;
}

i64 Frame::score() const {
    return static_cast<i64>(width) * 2 + static_cast<i64>(border) * 3
        + style_bonus(style) + effect_bonus(effect);
}

string Frame::row() const {
    return frame_id + " style=" + style + " width=" + to_string(width)
        + " border=" + to_string(border) + " effect=" + effect
        + " score=" + to_string(score());
}

Frame Frame::with_field(const string& key, const string& value) const {
    Frame changed = *this;
    if (key == "style") {
        if (!contains_name(STYLES, value)) throw ProtocolError{Status::BadArg, "ARG"};
        changed.style = value;
    } else if (key == "effect") {
        if (!contains_name(EFFECTS, value)) throw ProtocolError{Status::BadArg, "ARG"};
        changed.effect = value;
    } else if (key == "width") {
        changed.width = decode_int(value, 1, 2000);
    } else if (key == "border") {
        changed.border = decode_int(value, 0, 500);
    } else {
        throw ProtocolError{Status::BadArg, "ARG"};
    }
    return changed;
}

Frame build_frame(const string& id, const string& style, int width,
                  int border, const string& effect) {
    if (!contains_name(STYLES, style) || !contains_name(EFFECTS, effect)) {
        throw ProtocolError{Status::BadArg, "ARG"};
    }
    if (width < 1 || width > 2000 || border < 0 || border > 500) {
        throw ProtocolError{Status::BadArg, "ARG"};
    }
    return Frame{id, style, width, border, effect};
}

vector<Frame> sort_frames(const vector<Frame>& frames, const string& key) {
    vector<Frame> ordered = frames;
    stable_sort(ordered.begin(), ordered.end(), [&key](const Frame& left, const Frame& right) {
        if (key == "id") return left.frame_id < right.frame_id;
        if (key == "border" && left.border != right.border) return left.border > right.border;
        if (key == "width" && left.width != right.width) return left.width > right.width;
        if (key != "id" && key != "border" && key != "width" && left.score() != right.score()) {
            return left.score() > right.score();
        }
        if ((key == "score" || key == "id") && left.width != right.width) return left.width > right.width;
        return left.frame_id < right.frame_id;
    });
    return ordered;
}

}  // namespace engine
