#include "common.hpp"
using namespace std;
using namespace engine;

static i64 numeric_value(const Pattern &pattern, const string &key) {
    if (key == "score") return pattern.score;
    if (key == "scale") return pattern.scale;
    if (key == "rotation") return pattern.rotation;
    return pattern.opacity;
}

Selection engine::select_patterns(const Registry &registry, const Fields &fields) {
    reject_unknown(fields, {"motif", "blend", "min_scale", "max_scale", "min_opacity",
                            "max_opacity", "min_score", "max_score", "sort", "order", "limit"});
    const i64 lowScale = decode_int(has_field(fields, "min_scale") ? fields.values.at("min_scale") : "0", 0, 1000);
    const i64 highScale = decode_int(has_field(fields, "max_scale") ? fields.values.at("max_scale") : "1000", 0, 1000);
    const i64 lowOpacity = decode_int(has_field(fields, "min_opacity") ? fields.values.at("min_opacity") : "0", 0, 10000);
    const i64 highOpacity = decode_int(has_field(fields, "max_opacity") ? fields.values.at("max_opacity") : "10000", 0, 10000);
    const i64 lowScore = decode_int(has_field(fields, "min_score") ? fields.values.at("min_score") : "0", 0, 100000);
    const i64 highScore = decode_int(has_field(fields, "max_score") ? fields.values.at("max_score") : "100000", 0, 100000);
    if (lowScale > highScale || lowOpacity > highOpacity || lowScore > highScore) fail("ERR_RANGE");
    const string motif = has_field(fields, "motif") ? decode_choice(fields.values.at("motif"), {"dot", "stripe", "wave", "grid"}) : "";
    const string blend = has_field(fields, "blend") ? decode_choice(fields.values.at("blend"), {"normal", "multiply", "screen"}) : "";
    const string sortKey = decode_choice(has_field(fields, "sort") ? fields.values.at("sort") : "id", {"id", "score", "scale", "rotation", "opacity"});
    const string order = decode_choice(has_field(fields, "order") ? fields.values.at("order") : "asc", {"asc", "desc"});
    const i64 limitValue = decode_int(has_field(fields, "limit") ? fields.values.at("limit") : "1000", 1, 1000);
    Selection result;
    result.limit = static_cast<size_t>(limitValue);
    for (const Pattern &pattern : registry.all()) {
        if ((!motif.empty() && pattern.motif != motif) || (!blend.empty() && pattern.blend != blend)) continue;
        if (pattern.scale < lowScale || pattern.scale > highScale) continue;
        if (pattern.opacity < lowOpacity || pattern.opacity > highOpacity) continue;
        if (pattern.score < lowScore || pattern.score > highScore) continue;
        result.matches.push_back(pattern);
    }
    sort(result.matches.begin(), result.matches.end(), [&sortKey, &order](const Pattern &left, const Pattern &right) {
        int compare = 0;
        if (sortKey == "id") compare = left.pid < right.pid ? -1 : (left.pid > right.pid ? 1 : 0);
        else {
            const i64 a = numeric_value(left, sortKey);
            const i64 b = numeric_value(right, sortKey);
            compare = a < b ? -1 : (a > b ? 1 : 0);
        }
        if (order == "desc") compare = -compare;
        if (compare != 0) return compare < 0;
        return left.pid < right.pid;
    });
    return result;
}

vector<Pattern> engine::leaderboard(const Registry &registry, const Fields &fields) {
    reject_unknown(fields, {"k"});
    if (!has_field(fields, "k")) fail("ERR_ARG");
    const i64 count = decode_int(fields.values.at("k"), 1, 100);
    vector<Pattern> ranked = registry.all();
    sort(ranked.begin(), ranked.end(), [](const Pattern &left, const Pattern &right) {
        if (left.score != right.score) return left.score > right.score;
        if (left.opacity != right.opacity) return left.opacity > right.opacity;
        return left.pid < right.pid;
    });
    if (static_cast<size_t>(count) < ranked.size()) ranked.resize(static_cast<size_t>(count));
    return ranked;
}
