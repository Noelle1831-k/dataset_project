#include "common.hpp"

#include <algorithm>
#include <cctype>
#include <stdexcept>

using namespace std;

namespace engine {
namespace {

int compare_ident(const string &left, const string &right, bool descending) {
    if (left == right) {
        return 0;
    }
    const int base = left < right ? -1 : 1;
    return descending ? -base : base;
}

int compare_number(i64 left, i64 right, bool descending, const string &left_id,
                   const string &right_id) {
    if (left != right) {
        const int base = left < right ? -1 : 1;
        return descending ? -base : base;
    }
    return compare_ident(left_id, right_id, false);
}

int compare_targets(const Target &left, const Target &right, const string &sort_name,
                    bool descending) {
    if (sort_name == "DISTANCE") {
        return compare_number(left.distance, right.distance, descending,
                              left.ident, right.ident);
    }
    if (sort_name == "THREAT") {
        return compare_number(left.threat, right.threat, descending,
                              left.ident, right.ident);
    }
    if (sort_name == "PRIORITY") {
        return compare_number(left.priority, right.priority, descending,
                              left.ident, right.ident);
    }
    if (sort_name == "SCORE") {
        return compare_number(left.best, right.best, descending,
                              left.ident, right.ident);
    }
    return compare_ident(left.ident, right.ident, descending);
}

}  // namespace

vector<string> search_execute(const Registry &registry, const LexLine &line) {
    lex_ensure_keys(line, {"status", "min_threat", "max_distance", "sort", "order", "limit"});
    string status_text = lex_optional_text(line, "status", "ANY", 15);
    transform(status_text.begin(), status_text.end(), status_text.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    if (status_text != "ANY" && status_text != "ACTIVE" &&
        status_text != "ELIMINATED") {
        throw runtime_error("BAD_VALUE");
    }
    const i64 min_threat = lex_optional_int(line, "min_threat", 0, 100, 0);
    const i64 max_distance = lex_optional_int(line, "max_distance", 0, 9999, 9999);
    string sort_name = lex_optional_text(line, "sort", "ID", 10);
    transform(sort_name.begin(), sort_name.end(), sort_name.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    string order = lex_optional_text(line, "order", "ASC", 10);
    transform(order.begin(), order.end(), order.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    const i64 limit = lex_optional_int(line, "limit", 1, 128, 128);
    if ((sort_name != "ID" && sort_name != "DISTANCE" && sort_name != "THREAT" &&
         sort_name != "PRIORITY" && sort_name != "SCORE") ||
        (order != "ASC" && order != "DESC")) {
        throw runtime_error("BAD_VALUE");
    }
    vector<const Target *> selected;
    for (const auto &entry : registry.items()) {
        const Target &target = entry.second;
        if (status_text == "ACTIVE" && !target.active()) {
            continue;
        }
        if (status_text == "ELIMINATED" && target.active()) {
            continue;
        }
        if (target.threat < min_threat || target.distance > max_distance) {
            continue;
        }
        selected.push_back(&target);
    }
    const bool descending = order == "DESC";
    sort(selected.begin(), selected.end(),
         [&sort_name, descending](const Target *left, const Target *right) {
             return compare_targets(*left, *right, sort_name, descending) < 0;
         });
    const i64 matched = static_cast<i64>(selected.size());
    const i64 shown = min<i64>(limit, matched);
    vector<string> lines;
    for (i64 index = 0; index < shown; ++index) {
        lines.push_back(metrics_render_row("ROW", *selected[static_cast<size_t>(index)]));
    }
    lines.push_back("FILTER matched=" + to_string(matched) +
                    " shown=" + to_string(shown));
    return lines;
}

}  // namespace engine
