#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
i64 integer_mean(const vector<i64>& values) {
    i64 total = 0;
    for (i64 value : values) {
        total += value;
    }
    return total / static_cast<i64>(values.size());
}

i64 median_value(vector<i64> values) {
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

i64 p90_value(vector<i64> values) {
    sort(values.begin(), values.end());
    size_t size = values.size();
    size_t rank = (90 * size + 99) / 100 - 1;
    if (rank >= size) {
        rank = size - 1;
    }
    return values[rank];
}
}  // namespace

vector<string> engine::met_render_search(size_t matched, const vector<Item>& rows) {
    vector<string> lines;
    ostringstream header;
    header << "SEARCH matched=" << matched << " shown=" << rows.size();
    lines.push_back(header.str());
    for (const Item& item : rows) {
        lines.push_back(dom_line(item));
    }
    return lines;
}

Status engine::met_report(const Registry& registry, const Fields& fields,
                          vector<string>& lines) {
    if (!lex_check_keys(fields, {"group"})) {
        return Status::BadArg;
    }
    string group = fields.count("group") == 0 ? "region" : fields.at("group");
    if (group != "region" && group != "medium") {
        return Status::BadArg;
    }
    map<string, vector<Item>> buckets;
    i64 alerts = 0;
    for (const Item& item : registry.all_items()) {
        if (item.score >= kLandmarkThreshold) {
            alerts += 1;
        }
        const string& key = group == "region" ? item.region : item.medium;
        buckets[key].push_back(item);
    }
    ostringstream header;
    header << "REPORT group=" << group << " groups=" << buckets.size()
           << " alerts=" << alerts;
    lines.push_back(header.str());
    for (const auto& entry : buckets) {
        vector<i64> scores;
        const Item* top = &entry.second.front();
        for (const Item& item : entry.second) {
            scores.push_back(item.score);
            if (item.score > top->score ||
                (item.score == top->score && item.ident < top->ident)) {
                top = &item;
            }
        }
        ostringstream row;
        row << "GROUP key=" << entry.first << " count=" << entry.second.size()
            << " mean=" << integer_mean(scores) << " median=" << median_value(scores)
            << " p90=" << p90_value(scores) << " top=" << top->ident;
        lines.push_back(row.str());
    }
    return Status::Ok;
}
