#include "common.hpp"

namespace engine {

const vector<string>& kinds() {
    static const vector<string> values = {"rect", "ellipse", "text", "icon", "image"};
    return values;
}

const vector<string>& styles() {
    static const vector<string> values = {"solid", "outline", "dashed"};
    return values;
}

const vector<string>& labels() {
    static const vector<string> values = {"flow", "ref", "group"};
    return values;
}

int clamp_int(int value, int lo, int hi) {
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

bool fits_canvas(int x, int y, int w, int h) {
    if (x < 0 || y < 0 || w < 1 || h < 1) {
        return false;
    }
    if (x > kCanvasW || y > kCanvasH || w > kCanvasW || h > kCanvasH) {
        return false;
    }
    return x + w <= kCanvasW && y + h <= kCanvasH;
}

int box_area(const Element& element) {
    return element.w * element.h;
}

Element build_element(const string& eid, const string& kind, int x, int y,
                      int w, int h, const string& style, const string& note) {
    decode_id(eid);
    decode_enum(kind, kinds());
    decode_enum(style, styles());
    if (!fits_canvas(x, y, w, h)) {
        throw Failure("BAD_ARG");
    }
    if (!note.empty()) {
        decode_note(note);
    }
    Element element;
    element.eid = eid;
    element.kind = kind;
    element.x = x;
    element.y = y;
    element.w = w;
    element.h = h;
    element.style = style;
    element.note = note;
    return element;
}

void apply_move(Element& element, int dx, int dy) {
    element.x = clamp_int(element.x + dx, 0, kCanvasW - element.w);
    element.y = clamp_int(element.y + dy, 0, kCanvasH - element.h);
}

void apply_scale(Element& element, int scale_bp) {
    const i64 next_w = static_cast<i64>(element.w) * scale_bp / 10000;
    const i64 next_h = static_cast<i64>(element.h) * scale_bp / 10000;
    element.w = clamp_int(static_cast<int>(next_w), 1, kCanvasW - element.x);
    element.h = clamp_int(static_cast<int>(next_h), 1, kCanvasH - element.y);
}

string element_fields(const Element& element) {
    string text = "id=" + element.eid + " kind=" + element.kind;
    text += " x=" + std::to_string(element.x);
    text += " y=" + std::to_string(element.y);
    text += " w=" + std::to_string(element.w);
    text += " h=" + std::to_string(element.h);
    text += " style=" + element.style;
    return text;
}

}  // namespace engine
