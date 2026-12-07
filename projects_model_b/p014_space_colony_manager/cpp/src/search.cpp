#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::filter_structures(
    const vector<Structure>& items, const string& planet,
    const map<string, string>& args) {
    const vector<string> allowed = {"kind", "min_level", "max_level", "sort", "desc", "top"};
    for (const auto& entry : args) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) {
            throw GameError("ARG", "key=" + entry.first);
        }
    }
    const string kind = args.find("kind") == args.end() ? "" : lower_copy(args.at("kind"));
    if (!kind.empty() && BUILD_SPECS.find(kind) == BUILD_SPECS.end()) {
        throw GameError("ARG", "key=kind");
    }
    i64 min_level = 1;
    i64 max_level = MAX_LEVEL;
    if (args.find("min_level") != args.end() &&
        !parse_int(args.at("min_level"), 1, MAX_LEVEL, min_level)) {
        throw GameError("BOUNDS", "key=min_level");
    }
    if (args.find("max_level") != args.end() &&
        !parse_int(args.at("max_level"), 1, MAX_LEVEL, max_level)) {
        throw GameError("BOUNDS", "key=max_level");
    }
    if (min_level > max_level) {
        throw GameError("BOUNDS", "key=level_range");
    }
    const string sort_name = args.find("sort") == args.end() ? "id" : lower_copy(args.at("sort"));
    if (sort_name != "id" && sort_name != "level" && sort_name != "kind") {
        throw GameError("ARG", "key=sort");
    }
    i64 desc = 0;
    if (args.find("desc") != args.end() && !parse_int(args.at("desc"), 0, 1, desc)) {
        throw GameError("BOUNDS", "key=desc");
    }
    i64 top = 0;
    const bool has_top = args.find("top") != args.end();
    if (has_top && !parse_int(args.at("top"), 0, 100, top)) {
        throw GameError("BOUNDS", "key=top");
    }

    vector<Structure> chosen;
    for (const Structure& item : items) {
        if (!kind.empty() && item.kind != kind) {
            continue;
        }
        if (item.level < min_level || item.level > max_level) {
            continue;
        }
        chosen.push_back(item);
    }
    auto key_less = [&](const Structure& left, const Structure& right) {
        if (sort_name == "level") {
            return left.level == right.level ? left.id < right.id : left.level < right.level;
        }
        if (sort_name == "kind") {
            return left.kind == right.kind ? left.id < right.id : left.kind < right.kind;
        }
        return left.id < right.id;
    };
    sort(chosen.begin(), chosen.end(), [&](const Structure& left, const Structure& right) {
        return desc == 0 ? key_less(left, right) : key_less(right, left);
    });
    if (has_top && static_cast<size_t>(top) < chosen.size()) {
        chosen.resize(static_cast<size_t>(top));
    }
    vector<string> lines = {"OK FILTER count=" + to_string(chosen.size())};
    for (const Structure& item : chosen) {
        lines.push_back("STRUCT id=" + item.label() + " kind=" + item.kind +
                        " level=" + to_string(item.level) +
                        " output=" + to_string(structure_output(item.kind, item.level, planet)));
    }
    return lines;
}
