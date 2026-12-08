#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::pattern_score(i64 scale, i64 rotation, i64 opacity, i64 tiles) {
    const i64 turn = rotation < 0 ? -rotation : rotation;
    return scale * 4 + turn * 2 + opacity / 50 + tiles * 25;
}

string engine::alert_label(i64 score, i64 opacity) {
    string label;
    if (score >= HIGH_SCORE) label = "high_impact";
    if (opacity < LOW_OPACITY) label += label.empty() ? "low_opacity" : "+low_opacity";
    return label.empty() ? "none" : label;
}

Status engine::validate_pattern(const Pattern &pattern) {
    const bool motif_ok = pattern.motif == "dot" || pattern.motif == "stripe" ||
                          pattern.motif == "wave" || pattern.motif == "grid";
    const bool blend_ok = pattern.blend == "normal" || pattern.blend == "multiply" || pattern.blend == "screen";
    if (!motif_ok || !blend_ok || pattern.scale < 10 || pattern.scale > 1000 ||
        pattern.rotation < -180 || pattern.rotation > 180 || pattern.opacity < 0 ||
        pattern.opacity > 10000 || pattern.tiles < 1 || pattern.tiles > 64) return Status::BadArg;
    return Status::Ok;
}

Pattern engine::build_pattern(const Fields &fields) {
    Pattern pattern;
    pattern.pid = decode_id(require_field(fields, "id"));
    pattern.motif = decode_choice(require_field(fields, "motif"), {"dot", "stripe", "wave", "grid"});
    pattern.scale = decode_int(require_field(fields, "scale"), 10, 1000);
    pattern.rotation = decode_int(require_field(fields, "rotation"), -180, 180);
    pattern.opacity = decode_int(require_field(fields, "opacity"), 0, 10000);
    pattern.blend = decode_choice(require_field(fields, "blend"), {"normal", "multiply", "screen"});
    pattern.tiles = decode_int(require_field(fields, "tiles"), 1, 64);
    pattern.rev = 1;
    if (validate_pattern(pattern) != Status::Ok) fail("ERR_RANGE");
    pattern.score = pattern_score(pattern.scale, pattern.rotation, pattern.opacity, pattern.tiles);
    return pattern;
}

Pattern engine::revise_pattern(const Pattern &current, const string &motif, i64 scale,
                               i64 rotation, i64 opacity, const string &blend, i64 tiles) {
    Pattern next = current;
    next.motif = motif;
    next.scale = scale;
    next.rotation = rotation;
    next.opacity = opacity;
    next.blend = blend;
    next.tiles = tiles;
    next.rev += 1;
    if (validate_pattern(next) != Status::Ok) fail("ERR_RANGE");
    next.score = pattern_score(next.scale, next.rotation, next.opacity, next.tiles);
    return next;
}
