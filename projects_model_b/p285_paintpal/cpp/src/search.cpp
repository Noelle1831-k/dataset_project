#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct FilterOptions {
    string brush;
    string blend;
    i64 minOpacity = 0;
    i64 maxOpacity = 10000;
    string sort = "opacity_desc";
    i64 limit = 10;
};

Status parse_filter(const vector<string>& args, FilterOptions& options) {
    if (args.size() > 6) {
        return Status::Syntax;
    }
    bool seenBrush = false;
    bool seenBlend = false;
    bool seenMin = false;
    bool seenMax = false;
    bool seenSort = false;
    bool seenLimit = false;
    for (const string& token : args) {
        string key;
        string raw;
        if (!split_key_value(token, key, raw)) {
            return Status::Syntax;
        }
        bool* seen = nullptr;
        if (key == "brush") {
            seen = &seenBrush;
        } else if (key == "blend") {
            seen = &seenBlend;
        } else if (key == "min") {
            seen = &seenMin;
        } else if (key == "max") {
            seen = &seenMax;
        } else if (key == "sort") {
            seen = &seenSort;
        } else if (key == "limit") {
            seen = &seenLimit;
        } else {
            return Status::BadKey;
        }
        if (*seen) {
            return Status::BadKey;
        }
        Status status = Status::Ok;
        if (key == "brush") {
            if (!decode_choice(raw, brushes(), options.brush)) {
                status = Status::BadValue;
            }
        } else if (key == "blend") {
            if (!decode_choice(raw, blends(), options.blend)) {
                status = Status::BadValue;
            }
        } else if (key == "sort") {
            if (!decode_choice(raw, sorts(), options.sort)) {
                status = Status::BadValue;
            }
        } else if (key == "limit") {
            status = decode_bounded(raw, 0, 50, options.limit);
        } else if (key == "min") {
            status = decode_bounded(raw, 0, 10000, options.minOpacity);
        } else {
            status = decode_bounded(raw, 0, 10000, options.maxOpacity);
        }
        if (status != Status::Ok) {
            return status;
        }
        *seen = true;
    }
    if (options.minOpacity > options.maxOpacity) {
        return Status::BadValue;
    }
    return Status::Ok;
}

int order_rows(const Stroke& left, const Stroke& right, const string& mode) {
    i64 primary = 0;
    if (mode == "size_asc") {
        primary = left.size - right.size;
    } else if (mode == "opacity_desc") {
        primary = right.opacity - left.opacity;
    } else if (mode == "recent") {
        primary = right.sequence - left.sequence;
    }
    if (primary != 0) {
        return primary < 0 ? -1 : 1;
    }
    return id_compare(left.ident, right.ident);
}
}  // namespace

StrokeSearch::StrokeSearch(Registry& registry) : registry_(registry) {}

vector<string> StrokeSearch::execute(const vector<string>& args) {
    FilterOptions options;
    Status status = parse_filter(args, options);
    if (status != Status::Ok) {
        return {status_code(status)};
    }
    vector<Stroke> matched;
    for (const Stroke& row : registry_.values()) {
        bool brushOk = options.brush.empty() || row.brush == options.brush;
        bool blendOk = options.blend.empty() || row.blend == options.blend;
        if (brushOk && blendOk && row.opacity >= options.minOpacity
                && row.opacity <= options.maxOpacity) {
            matched.push_back(row);
        }
    }
    sort(matched.begin(), matched.end(), [&options](const Stroke& left,
                                                   const Stroke& right) {
        return order_rows(left, right, options.sort) < 0;
    });
    size_t shown = matched.size();
    if (options.limit >= 0 && static_cast<size_t>(options.limit) < shown) {
        shown = static_cast<size_t>(options.limit);
    }
    vector<string> lines = {"FILTER matched=" + to_string(matched.size())
        + " shown=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Stroke& row = matched[index];
        lines.push_back("ROW id=" + row.ident + " brush=" + row.brush
            + " size=" + to_string(row.size) + " opacity=" + to_string(row.opacity)
            + " blend=" + row.blend);
    }
    return lines;
}
