#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool hasKey(const Args &args, const string &key) {
    return args.find(key) != args.end();
}

void sortRows(vector<Shape> &rows, const string &mode) {
    if (mode == "area_desc") {
        sort(rows.begin(), rows.end(), [](const Shape &a, const Shape &b) {
            if (a.area() != b.area()) {
                return a.area() > b.area();
            }
            return a.ident < b.ident;
        });
    } else if (mode == "area_asc") {
        sort(rows.begin(), rows.end(), [](const Shape &a, const Shape &b) {
            if (a.area() != b.area()) {
                return a.area() < b.area();
            }
            return a.ident < b.ident;
        });
    } else if (mode == "id_desc") {
        sort(rows.begin(), rows.end(), [](const Shape &a, const Shape &b) {
            return a.ident > b.ident;
        });
    } else {
        sort(rows.begin(), rows.end(), [](const Shape &a, const Shape &b) {
            return a.ident < b.ident;
        });
    }
}

}  // namespace

vector<Shape> engine::leaderboard(const vector<Shape> &shapes, size_t count) {
    vector<Shape> rows = shapes;
    sortRows(rows, "area_desc");
    const size_t usable = min(count, rows.size());
    rows.resize(usable);
    return rows;
}

string engine::filterShapes(const vector<Shape> &shapes, const Args &args,
                            vector<Shape> &rows) {
    string error;
    if (requireKeys(args, {"type", "min_area", "max_area", "sort", "top"}, {}, error)
        != Status::Ok) {
        return error;
    }
    string kind = "";
    if (hasKey(args, "type")) {
        kind = args.at("type");
        if (kind != "rect" && kind != "circle" && kind != "polygon") {
            return "ARG";
        }
    }
    i64 lower = 0;
    i64 upper = 2000000001;
    bool hasUpper = false;
    if (hasKey(args, "min_area") &&
        parseInteger(args.at("min_area"), 0, 2000000000, lower) != Status::Ok) {
        return "ARG";
    }
    if (hasKey(args, "max_area")) {
        if (parseInteger(args.at("max_area"), 0, 2000000000, upper) != Status::Ok) {
            return "ARG";
        }
        hasUpper = true;
    }
    if (hasUpper && lower > upper) {
        return "ARG";
    }
    string mode = hasKey(args, "sort") ? args.at("sort") : "id_asc";
    if (mode != "area_desc" && mode != "area_asc" &&
        mode != "id_asc" && mode != "id_desc") {
        return "ARG";
    }
    size_t limit = 0;
    bool bounded = false;
    if (hasKey(args, "top")) {
        i64 raw = 0;
        if (parseInteger(args.at("top"), 1, 100, raw) != Status::Ok) {
            return "ARG";
        }
        limit = static_cast<size_t>(raw);
        bounded = true;
    }
    rows.clear();
    for (const Shape &shape : shapes) {
        if (!kind.empty() && kindName(shape.kind) != kind) {
            continue;
        }
        const i64 area = shape.area();
        if (area < lower || (hasUpper && area > upper)) {
            continue;
        }
        rows.push_back(shape);
    }
    sortRows(rows, mode);
    if (bounded && rows.size() > limit) {
        rows.resize(limit);
    }
    return "";
}
