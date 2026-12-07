#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool is_sort_key(const string &value) {
    return value == "id" || value == "area" || value == "x" || value == "y";
}

}  // namespace

FilterSpec engine::srch_parse(const vector<string> &tokens) {
    FilterSpec spec;
    set<string> seen;
    for (const string &token : tokens) {
        size_t equals = token.find('=');
        if (equals == string::npos || equals == 0 || token.find('=', equals + 1) != string::npos) {
            throw EngineError("SYNTAX");
        }
        string key = token.substr(0, equals);
        string text = token.substr(equals + 1);
        if (!seen.insert(key).second) {
            throw EngineError("ARG");
        }
        if (key == "sort") {
            if (!is_sort_key(text)) {
                throw EngineError("ARG");
            }
            spec.sort = text;
        } else if (key == "min_w") {
            spec.min_w = lex_uint(text, MAX_SIDE);
        } else if (key == "max_w") {
            spec.max_w = lex_uint(text, MAX_SIDE);
        } else if (key == "rot") {
            spec.rotation = dom_rotation(lex_uint(text, 270));
        } else if (key == "border_min") {
            spec.border_min = lex_uint(text, MAX_BORDER);
        } else if (key == "border_max") {
            spec.border_max = lex_uint(text, MAX_BORDER);
        } else if (key == "limit") {
            spec.limit = lex_uint(text, MAX_STEPS);
        } else {
            throw EngineError("ARG");
        }
    }
    if (spec.min_w >= 0 && spec.max_w >= 0 && spec.min_w > spec.max_w) {
        throw EngineError("ARG");
    }
    if (spec.border_min >= 0 && spec.border_max >= 0 && spec.border_min > spec.border_max) {
        throw EngineError("ARG");
    }
    return spec;
}

bool engine::srch_matches(const Placement &placement, const FilterSpec &spec) {
    if (spec.min_w >= 0 && placement.w < spec.min_w) {
        return false;
    }
    if (spec.max_w >= 0 && placement.w > spec.max_w) {
        return false;
    }
    if (spec.rotation >= 0 && placement.rotation != spec.rotation) {
        return false;
    }
    if (spec.border_min >= 0 && placement.border < spec.border_min) {
        return false;
    }
    if (spec.border_max >= 0 && placement.border > spec.border_max) {
        return false;
    }
    return true;
}

vector<const Placement *> engine::srch_select(const Canvas &canvas, const FilterSpec &spec) {
    vector<const Placement *> chosen;
    for (const auto &entry : canvas.placements) {
        if (srch_matches(entry.second, spec)) {
            chosen.push_back(&entry.second);
        }
    }
    sort(chosen.begin(), chosen.end(), [&spec](const Placement *left, const Placement *right) {
        if (spec.sort == "area" && left->area() != right->area()) {
            return left->area() > right->area();
        }
        if ((spec.sort == "area" || spec.sort == "x") && left->x != right->x) {
            return left->x < right->x;
        }
        if (spec.sort == "area" || spec.sort == "x") {
            if (left->y != right->y) {
                return left->y < right->y;
            }
            return left->image_id < right->image_id;
        }
        if (spec.sort == "y") {
            if (left->y != right->y) {
                return left->y < right->y;
            }
            if (left->x != right->x) {
                return left->x < right->x;
            }
            return left->image_id < right->image_id;
        }
        return left->image_id < right->image_id;
    });
    if (spec.limit > 0 && chosen.size() > static_cast<size_t>(spec.limit)) {
        chosen.resize(static_cast<size_t>(spec.limit));
    }
    return chosen;
}
