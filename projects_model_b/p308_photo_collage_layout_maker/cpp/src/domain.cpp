#include "common.hpp"

#include <cmath>

using namespace std;
using namespace engine;

static const char* EFFECT_NAMES[] = {"none", "mono", "warm", "cool", "vignette"};
static const i64 MAX_SIDE = 10000;
static const i64 MAX_SLOTS = 64;
static const i64 MAX_BORDER = 32;

i64 engine::photo_area(const Photo& photo) {
    return photo.w * photo.h;
}

i64 engine::canvas_area(const Template& layout) {
    return layout.canvas_w * layout.canvas_h;
}

string engine::frame_text(const Photo& photo) {
    return to_string(photo.x) + "," + to_string(photo.y) + "," +
           to_string(photo.w) + "," + to_string(photo.h);
}

bool engine::valid_effect(const string& effect) {
    for (const char* name : EFFECT_NAMES) {
        if (effect == name) {
            return true;
        }
    }
    return false;
}

void engine::check_frame(i64 x, i64 y, i64 w, i64 h, i64 canvas_w, i64 canvas_h) {
    if (x < 0 || y < 0 || w < 1 || h < 1) {
        throw ProtocolError(Status::BadArg);
    }
    if (x + w > canvas_w || y + h > canvas_h) {
        throw ProtocolError(Status::BadArg);
    }
}

Template engine::make_template(const FieldMap& fields) {
    require_exact(fields, {"id", "name", "canvas"}, {"capacity"});
    Template layout;
    layout.id = parse_ident(fields.at("id"));
    layout.name = parse_ident(fields.at("name"));
    IntPair canvas = parse_pair(fields.at("canvas"), 1, MAX_SIDE);
    layout.canvas_w = canvas.first;
    layout.canvas_h = canvas.second;
    layout.capacity = fields.count("capacity") > 0
        ? parse_int(fields.at("capacity"), 1, MAX_SLOTS) : 4;
    return layout;
}

Photo engine::make_photo(const FieldMap& fields, const Template& layout) {
    require_exact(fields, {"id", "template", "slot", "x", "y", "w", "h"});
    if (fields.at("template") != layout.id) {
        throw ProtocolError(Status::BadArg);
    }
    Photo photo;
    photo.id = parse_ident(fields.at("id"));
    photo.template_id = layout.id;
    photo.slot = parse_int(fields.at("slot"), 1, layout.capacity);
    photo.x = parse_int(fields.at("x"), 0, MAX_SIDE);
    photo.y = parse_int(fields.at("y"), 0, MAX_SIDE);
    photo.w = parse_int(fields.at("w"), 1, MAX_SIDE);
    photo.h = parse_int(fields.at("h"), 1, MAX_SIDE);
    check_frame(photo.x, photo.y, photo.w, photo.h,
                layout.canvas_w, layout.canvas_h);
    return photo;
}

Photo engine::adjusted_photo(const Photo& source, const FieldMap& fields) {
    require_exact(fields, {"id"}, {"x", "y", "w", "h"});
    if (fields.count("x") == 0 && fields.count("y") == 0 &&
        fields.count("w") == 0 && fields.count("h") == 0) {
        throw ProtocolError(Status::BadArg);
    }
    Photo candidate = source;
    candidate.x = parse_int(fields.count("x") > 0 ? fields.at("x") : to_string(source.x), 0, MAX_SIDE);
    candidate.y = parse_int(fields.count("y") > 0 ? fields.at("y") : to_string(source.y), 0, MAX_SIDE);
    candidate.w = parse_int(fields.count("w") > 0 ? fields.at("w") : to_string(source.w), 1, MAX_SIDE);
    candidate.h = parse_int(fields.count("h") > 0 ? fields.at("h") : to_string(source.h), 1, MAX_SIDE);
    return candidate;
}

Photo engine::styled_photo(const Photo& source, const FieldMap& fields) {
    require_exact(fields, {"id", "border", "effect"});
    Photo candidate = source;
    candidate.border = parse_int(fields.at("border"), 0, MAX_BORDER);
    string effect = fields.at("effect");
    transform(effect.begin(), effect.end(), effect.begin(),
              [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
    if (!valid_effect(effect)) {
        throw ProtocolError(Status::BadArg);
    }
    candidate.effect = effect;
    return candidate;
}
