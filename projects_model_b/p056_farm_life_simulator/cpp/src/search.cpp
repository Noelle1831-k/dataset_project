#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

struct Row {
    int id;
    string name;
    i64 value;
};

bool byId(const Row &left, const Row &right) {
    return left.id < right.id;
}

bool byName(const Row &left, const Row &right) {
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.id < right.id;
}

bool byValue(const Row &left, const Row &right) {
    if (left.value != right.value) {
        return left.value > right.value;
    }
    return left.id < right.id;
}

string lowerWord(const string &raw) {
    string out;
    for (char ch : raw) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    return out;
}

}  // namespace

vector<string> engine::srch_filter(Registry &reg, const map<string, string> &pairs) {
    const string *rawKind = lex_find(pairs, "kind");
    if (rawKind == nullptr) {
        throw Fault{"ERR MISSING_ARG"};
    }
    string kind = lowerWord(*rawKind);
    if (kind != "crop" && kind != "animal") {
        throw Fault{"ERR BAD_KIND"};
    }
    string sortKey = "id";
    const string *rawSort = lex_find(pairs, "sort");
    if (rawSort != nullptr) {
        sortKey = lowerWord(*rawSort);
    }
    if (sortKey != "id" && sortKey != "name" && sortKey != "value") {
        throw Fault{"ERR BAD_SORT"};
    }
    i64 minimum = lex_optional(pairs, "min", 0, 0, 100000);
    i64 limit = lex_optional(pairs, "limit", 0, 0, 50);
    vector<Row> rows;
    if (kind == "crop") {
        for (const Plot &plot : reg.plots) {
            if (!plot.crop.empty() && plot.progress >= minimum) {
                rows.push_back(Row{plot.id, plot.crop, plot.progress});
            }
        }
    } else {
        for (const Pen &pen : reg.pens) {
            if (!pen.animal.empty() && pen.produced >= minimum) {
                rows.push_back(Row{pen.id, pen.animal, pen.produced});
            }
        }
    }
    if (sortKey == "name") {
        std::sort(rows.begin(), rows.end(), byName);
    } else if (sortKey == "value") {
        std::sort(rows.begin(), rows.end(), byValue);
    } else {
        std::sort(rows.begin(), rows.end(), byId);
    }
    if (limit > 0 && static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    vector<string> lines;
    i64 total = 0;
    for (const Row &row : rows) {
        total += row.value;
        lines.push_back("ROW id=" + to_string(row.id) + " kind=" + kind + " name=" + row.name +
                        " value=" + to_string(row.value));
    }
    lines.push_back("END count=" + to_string(rows.size()) + " total=" + to_string(total));
    return lines;
}
