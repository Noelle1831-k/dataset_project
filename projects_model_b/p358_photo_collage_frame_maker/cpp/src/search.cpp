#include "common.hpp"
using namespace std;
using namespace engine;

struct FilterParams {
    bool has_placed = false, has_frame = false, has_layer = false;
    bool has_min = false, has_max = false, has_limit = false;
    bool descending = false;
    i64 placed = 0, layer = 0, min_scale = 0, max_scale = 0, limit = 0;
    Frame frame = Frame::None;
    string sort = "id";
};

static bool parse_filter(const vector<string> &args, FilterParams &params) {
    set<string> seen;
    for (const string &fragment : args) {
        string key, raw;
        if (!lex_field(fragment, key, raw) || seen.count(key) != 0) return false;
        if (key == "placed") {
            if (!lex_parse_int(raw, 0, 1, params.placed)) return false;
            params.has_placed = true;
        } else if (key == "frame") {
            if (!lex_frame(raw, params.frame)) return false;
            params.has_frame = true;
        } else if (key == "layer") {
            if (!lex_parse_int(raw, 0, 9, params.layer)) return false;
            params.has_layer = true;
        } else if (key == "min_scale" || key == "max_scale") {
            i64 value = 0;
            if (!lex_parse_int(raw, 1000, 20000, value)) return false;
            if (key == "min_scale") { params.min_scale = value; params.has_min = true; }
            else { params.max_scale = value; params.has_max = true; }
        } else if (key == "sort") {
            transform(raw.begin(), raw.end(), raw.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
            if (raw != "id" && raw != "area" && raw != "scale" && raw != "layer") return false;
            params.sort = raw;
        } else if (key == "order") {
            transform(raw.begin(), raw.end(), raw.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
            if (raw != "asc" && raw != "desc") return false;
            params.descending = raw == "desc";
        } else if (key == "limit") {
            if (!lex_parse_int(raw, 1, 128, params.limit)) return false;
            params.has_limit = true;
        } else {
            return false;
        }
        seen.insert(key);
    }
    if (params.has_min && params.has_max && params.min_scale > params.max_scale) return false;
    return true;
}

static string render_item(const Photo &photo) {
    Dims dims = outer_dims(photo);
    return "ITEM id=" + photo.id + " frame=" + frame_name(photo.frame)
        + " placed=" + (photo.placed ? "1" : "0") + " layer=" + to_string(photo.layer)
        + " x=" + to_string(photo.x) + " y=" + to_string(photo.y)
        + " scale_bp=" + to_string(photo.scale_bp) + " rot=" + to_string(photo.rotation)
        + " outer=" + to_string(dims.width) + "x" + to_string(dims.height)
        + " area=" + to_string(visible_area(photo));
}

bool engine::run_filter(Registry &registry, const vector<string> &args, vector<string> &out) {
    FilterParams params;
    if (!parse_filter(args, params)) {
        out = {"ERR BAD_ARGS"};
        return false;
    }
    vector<Photo> selected;
    for (const Photo &photo : registry.ordered()) {
        if (params.has_placed && (photo.placed ? 1 : 0) != params.placed) continue;
        if (params.has_frame && photo.frame != params.frame) continue;
        if (params.has_layer && photo.layer != params.layer) continue;
        if (params.has_min && photo.scale_bp < params.min_scale) continue;
        if (params.has_max && photo.scale_bp > params.max_scale) continue;
        selected.push_back(photo);
    }
    size_t total = selected.size();
    sort(selected.begin(), selected.end(), [&params](const Photo &a, const Photo &b) {
        i64 av = 0, bv = 0;
        if (params.sort == "id") {
            if (a.id != b.id) return params.descending ? a.id > b.id : a.id < b.id;
            return false;
        }
        if (params.sort == "area") { av = visible_area(a); bv = visible_area(b); }
        else if (params.sort == "scale") { av = a.scale_bp; bv = b.scale_bp; }
        else { av = a.layer; bv = b.layer; }
        if (av != bv) return params.descending ? av > bv : av < bv;
        return a.id < b.id;
    });
    if (params.has_limit && static_cast<i64>(selected.size()) > params.limit) {
        selected.resize(static_cast<size_t>(params.limit));
    }
    out.clear();
    out.push_back("FILTER count=" + to_string(selected.size()) + " total=" + to_string(total));
    for (const Photo &photo : selected) out.push_back(render_item(photo));
    return true;
}
