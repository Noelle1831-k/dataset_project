#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
string uppercase(string value) {
    for (char &ch : value) ch = static_cast<char>(toupper(ch));
    return value;
}
}  // namespace

SearchResult engine::filter_items(const vector<Threat> &items,
                                  const vector<string> &args) {
    if (args.empty()) return SearchResult{StatusCode::BadArg, {}};
    const string mode = uppercase(args[0]);
    if (mode == "STATUS") {
        if (args.size() != 2) return SearchResult{StatusCode::BadArg, {}};
        const string wanted = uppercase(args[1]);
        if (wanted != "ACTIVE" && wanted != "QUARANTINED") {
            return SearchResult{StatusCode::BadArg, {}};
        }
        vector<Threat> rows;
        for (const Threat &item : items) {
            if (status_token(item) == wanted) rows.push_back(item);
        }
        return SearchResult{StatusCode::Ok, rows};
    }
    if (mode == "ZONE") {
        if (args.size() != 2 || !valid_zone(args[1])) {
            return SearchResult{StatusCode::BadArg, {}};
        }
        vector<Threat> rows;
        for (const Threat &item : items) {
            if (item.zone == args[1]) rows.push_back(item);
        }
        return SearchResult{StatusCode::Ok, rows};
    }
    if (mode == "RISK") {
        if (args.size() != 3) return SearchResult{StatusCode::BadArg, {}};
        i64 low = 0;
        i64 high = 0;
        if (!parse_bounded(args[1], 0, 10000, low) ||
            !parse_bounded(args[2], 0, 10000, high) || low > high) {
            return SearchResult{StatusCode::BadArg, {}};
        }
        vector<Threat> rows;
        for (const Threat &item : items) {
            if (low <= item.risk && item.risk <= high) rows.push_back(item);
        }
        return SearchResult{StatusCode::Ok, rows};
    }
    return SearchResult{StatusCode::BadArg, {}};
}

vector<Threat> engine::top_k(const vector<Threat> &items, int count) {
    vector<Threat> ordered = items;
    sort(ordered.begin(), ordered.end(),
         [](const Threat &left, const Threat &right) {
             if (left.risk != right.risk) return left.risk > right.risk;
             if (left.threats != right.threats) {
                 return left.threats > right.threats;
             }
             return left.id < right.id;
         });
    if (count < static_cast<int>(ordered.size())) {
        ordered.resize(static_cast<size_t>(count));
    }
    return ordered;
}
