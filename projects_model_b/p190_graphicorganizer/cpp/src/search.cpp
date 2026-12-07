#include "common.hpp"
using namespace std;
using namespace engine;

static string choice(const Fields &fields, const string &key, Words allowed) {
    if (!fields.count(key)) return "";
    string word = decode_word(fields.at(key), "word");
    for (const char *value : allowed) if (word == value) return word;
    throw EngineError{Status::BadArg};
}

static bool optional_int(const Fields &fields, const string &key, i64 low, i64 high, i64 &out) {
    if (!fields.count(key)) return false;
    out = decode_int(fields.at(key), low, high);
    return true;
}

static bool before(const Element &a, const Element &b, const string &key, const string &order) {
    if (key == "id") {
        if (a.id == b.id) return false;
        return order == "desc" ? a.id > b.id : a.id < b.id;
    }
    i64 av = key == "x" ? a.x : key == "y" ? a.y : key == "area" ? area_of(a) : a.layer;
    i64 bv = key == "x" ? b.x : key == "y" ? b.y : key == "area" ? area_of(b) : b.layer;
    if (av != bv) return order == "desc" ? av > bv : av < bv;
    return a.id < b.id;
}

vector<Element> engine::query(const Registry &registry, const Fields &fields) {
    require_fields(fields, {"kind", "style", "layer", "minx", "maxx", "sort", "order", "limit"});
    string kind = choice(fields, "kind", {"shape", "icon", "image", "label"});
    string style = choice(fields, "style", {"flat", "outline", "shadow", "accent"});
    i64 layer = 0, minx = 0, maxx = 0, limit = 0;
    bool has_layer = optional_int(fields, "layer", 0, 99, layer);
    bool has_min = optional_int(fields, "minx", 0, 10000, minx);
    bool has_max = optional_int(fields, "maxx", 0, 10000, maxx);
    if (has_min && has_max && minx > maxx) throw EngineError{Status::BadArg};
    string sort_key = choice(fields, "sort", {"id", "x", "y", "area", "layer"});
    if (sort_key.empty()) sort_key = "id";
    string order = choice(fields, "order", {"asc", "desc"});
    if (order.empty()) order = "asc";
    bool has_limit = optional_int(fields, "limit", 0, 1000, limit);
    vector<Element> matches;
    for (const Element &entry : registry.all()) {
        if (!kind.empty() && entry.kind != kind) continue;
        if (!style.empty() && entry.style != style) continue;
        if (has_layer && entry.layer != layer) continue;
        if (has_min && entry.x < minx) continue;
        if (has_max && entry.x > maxx) continue;
        matches.push_back(entry);
    }
    sort(matches.begin(), matches.end(),
         [&](const Element &a, const Element &b) { return before(a, b, sort_key, order); });
    if (has_limit && static_cast<i64>(matches.size()) > limit)
        matches.resize(static_cast<size_t>(limit));
    return matches;
}
