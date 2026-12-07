#include "common.hpp"

using namespace std;
using namespace engine;

static int compare_text(const string& left, const string& right) {
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static bool layer_less(const Photo& left, const Photo& right, const string& mode) {
    i64 diff = 0;
    if (mode == "area") {
        diff = photo_area(right) - photo_area(left);
    } else if (mode == "width") {
        diff = right.w - left.w;
    } else if (mode == "height") {
        diff = right.h - left.h;
    } else if (mode == "slot") {
        diff = left.slot - right.slot;
    } else {
        diff = compare_text(left.id, right.id);
    }
    if (diff != 0) {
        return diff < 0;
    }
    int text = compare_text(left.template_id, right.template_id);
    if (text != 0) {
        return text < 0;
    }
    if (left.slot != right.slot) {
        return left.slot < right.slot;
    }
    return left.id < right.id;
}

FilterRule engine::parse_filter(const FieldMap& fields) {
    require_exact(fields, {}, {"template", "effect", "min_w", "max_w",
                               "min_area", "max_area", "sort", "limit"});
    FilterRule rule;
    if (fields.count("template") > 0) {
        rule.has_template = true;
        rule.template_id = parse_ident(fields.at("template"));
    }
    if (fields.count("effect") > 0) {
        string effect = fields.at("effect");
        transform(effect.begin(), effect.end(), effect.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (!valid_effect(effect)) {
            throw ProtocolError(Status::BadArg);
        }
        rule.has_effect = true;
        rule.effect = effect;
    }
    if (fields.count("min_w") > 0) {
        rule.min_w = parse_int(fields.at("min_w"), 0, 10000);
    }
    if (fields.count("max_w") > 0) {
        rule.max_w = parse_int(fields.at("max_w"), 0, 10000);
    }
    if (fields.count("min_area") > 0) {
        rule.min_area = parse_int(fields.at("min_area"), 0, 100000000);
    }
    if (fields.count("max_area") > 0) {
        rule.max_area = parse_int(fields.at("max_area"), 0, 100000000);
    }
    if (rule.min_w > rule.max_w || rule.min_area > rule.max_area) {
        throw ProtocolError(Status::BadArg);
    }
    if (fields.count("sort") > 0) {
        string mode = fields.at("sort");
        transform(mode.begin(), mode.end(), mode.begin(),
                  [](unsigned char ch) { return static_cast<char>(tolower(ch)); });
        if (mode != "area" && mode != "width" && mode != "height" &&
            mode != "slot" && mode != "id") {
            throw ProtocolError(Status::BadArg);
        }
        rule.sort_mode = mode;
    }
    if (fields.count("limit") > 0) {
        rule.limit = parse_int(fields.at("limit"), 1, 100);
    }
    return rule;
}

vector<Photo> engine::select_layers(const vector<Photo>& photos, const FieldMap& fields) {
    FilterRule rule = parse_filter(fields);
    vector<Photo> matched;
    for (const Photo& photo : photos) {
        if (rule.has_template && photo.template_id != rule.template_id) {
            continue;
        }
        if (rule.has_effect && photo.effect != rule.effect) {
            continue;
        }
        i64 area = photo_area(photo);
        if (photo.w < rule.min_w || photo.w > rule.max_w ||
            area < rule.min_area || area > rule.max_area) {
            continue;
        }
        matched.push_back(photo);
    }
    string mode = rule.sort_mode;
    sort(matched.begin(), matched.end(), [&mode](const Photo& left, const Photo& right) {
        return layer_less(left, right, mode);
    });
    if (static_cast<i64>(matched.size()) > rule.limit) {
        matched.resize(static_cast<size_t>(rule.limit));
    }
    return matched;
}

string engine::render_photo(const Photo& photo) {
    return "PHOTO id=" + photo.id + " template=" + photo.template_id +
           " slot=" + to_string(photo.slot) + " frame=" + frame_text(photo) +
           " border=" + to_string(photo.border) + " effect=" + photo.effect +
           " area=" + to_string(photo_area(photo));
}
