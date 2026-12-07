#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr i64 kMaxValue = 1000000;
constexpr size_t kMaxLimit = 300;
const set<string> kFilterKeys = {"group", "tag", "min", "max", "sort", "limit"};

struct FilterSetup {
    bool has_group = false;
    string group;
    bool has_tag = false;
    string tag;
    i64 low = 0;
    i64 high = kMaxValue;
    string field = "id";
    size_t limit = kMaxLimit;
};

FilterSetup filter_setup(const vector<string>& args) {
    const map<string, string> options = parse_options(args, kFilterKeys);
    FilterSetup setup;
    if (options.count("group")) {
        setup.has_group = true;
        setup.group = require_token(options.at("group"), Status::BadGroup);
    }
    if (options.count("tag")) {
        setup.has_tag = true;
        setup.tag = require_token(options.at("tag"), Status::BadTag);
    }
    setup.low = parse_integer(options.count("min") ? options.at("min") : "0",
                              0, kMaxValue, Status::BadArg);
    setup.high = parse_integer(options.count("max") ? options.at("max") : "1000000",
                               0, kMaxValue, Status::BadArg);
    if (setup.low > setup.high) throw ProtocolError{Status::BadArg};
    if (options.count("sort")) setup.field = options.at("sort");
    if (setup.field != "id" && setup.field != "value" &&
        setup.field != "group" && setup.field != "tag") {
        throw ProtocolError{Status::BadArg};
    }
    if (options.count("limit")) {
        setup.limit = static_cast<size_t>(parse_integer(options.at("limit"), 0,
                                                        static_cast<i64>(kMaxLimit),
                                                        Status::BadArg));
    }
    return setup;
}

void sort_rows(vector<Record>& rows, const string& field) {
    sort(rows.begin(), rows.end(), [&field](const Record& left, const Record& right) {
        if (field == "value" && left.value != right.value) return left.value < right.value;
        if (field == "group" && left.group != right.group) return left.group < right.group;
        if (field == "tag" && left.tag != right.tag) return left.tag < right.tag;
        return left.id < right.id;
    });
}
}

SearchService::SearchService(const Registry& registry) : registry_(registry) {}

vector<string> SearchService::filter_lines(const vector<string>& args) const {
    const FilterSetup setup = filter_setup(args);
    vector<Record> matched;
    for (const Record& record : registry_.ordered()) {
        if (setup.has_group && record.group != setup.group) continue;
        if (setup.has_tag && record.tag != setup.tag) continue;
        if (record.value < setup.low || record.value > setup.high) continue;
        matched.push_back(record);
    }
    sort_rows(matched, setup.field);
    const size_t shown = min(matched.size(), setup.limit);
    vector<string> lines = {"FILTER matched=" + to_string(matched.size()) +
                            " shown=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) lines.push_back(row_line(matched[index]));
    lines.push_back("END");
    return lines;
}

vector<string> SearchService::leaderboard_lines(const vector<string>& args) const {
    const set<string> keys = {"k", "min_count"};
    const map<string, string> options = parse_options(args, keys);
    const i64 k = parse_integer(options.count("k") ? options.at("k") : "5",
                                1, 100, Status::BadArg);
    const i64 minimum = parse_integer(options.count("min_count") ? options.at("min_count") : "1",
                                      0, 100, Status::BadArg);
    map<string, vector<Record>> groups;
    for (const Record& record : registry_.ordered()) groups[record.group].push_back(record);
    struct Ranked {
        string name;
        i64 count;
        i64 mean;
        i64 median;
    };
    vector<Ranked> ranked;
    for (const auto& entry : groups) {
        if (static_cast<i64>(entry.second.size()) < minimum) continue;
        const Stats stats = numeric_stats(entry.second);
        ranked.push_back({entry.first, stats.count, stats.mean, stats.median});
    }
    sort(ranked.begin(), ranked.end(), [](const Ranked& left, const Ranked& right) {
        if (left.mean != right.mean) return left.mean > right.mean;
        return left.name < right.name;
    });
    const size_t shown = min(ranked.size(), static_cast<size_t>(k));
    vector<string> lines = {"LEADERBOARD groups=" + to_string(shown)};
    for (size_t index = 0; index < shown; ++index) {
        const Ranked& item = ranked[index];
        lines.push_back("RANK pos=" + to_string(index + 1) + " group=" + item.name +
                        " count=" + to_string(item.count) + " mean=" + to_string(item.mean) +
                        " median=" + to_string(item.median));
    }
    lines.push_back("END");
    return lines;
}
