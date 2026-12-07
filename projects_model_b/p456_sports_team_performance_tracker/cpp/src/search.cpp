#include "common.hpp"

#include <algorithm>
#include <utility>

using namespace std;
using namespace engine;

namespace {

using Row = pair<string, i64>;

bool row_less(const Row& left, const Row& right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

bool allowed_key(const string& key, initializer_list<const char*> names) {
    for (const char* name : names) {
        if (key == name) {
            return true;
        }
    }
    return false;
}

}  // namespace

namespace engine {

CommandResult filter_teams(const Registry& registry, const Command& command) {
    CommandResult result;
    for (const char* name : {"metric", "min"}) {
        if (argument(command, name) == nullptr) {
            result.status = Status::BadArg;
            result.detail = name;
            return result;
        }
    }
    for (const auto& item : command.args) {
        if (!allowed_key(item.first, {"metric", "min", "max", "league"})) {
            result.status = Status::BadArg;
            result.detail = item.first;
            return result;
        }
    }
    const string metric = *argument(command, "metric");
    if (!valid_metric(metric)) {
        result.status = Status::BadArg;
        result.detail = "metric";
        return result;
    }
    i64 low = 0;
    if (!decode_int(*argument(command, "min"), low)) {
        result.status = Status::BadArg;
        result.detail = "min";
        return result;
    }
    i64 high = 0;
    bool has_high = argument(command, "max") != nullptr;
    if (has_high && !decode_int(*argument(command, "max"), high)) {
        result.status = Status::BadArg;
        result.detail = "max";
        return result;
    }
    if (low < 0 || (has_high && high < 0)) {
        result.status = Status::Range;
        result.detail = "bounds";
        return result;
    }
    string league;
    bool has_league = argument(command, "league") != nullptr;
    if (has_league) {
        league = *argument(command, "league");
        if (validate_league(league) != Status::Ok) {
            result.status = Status::BadArg;
            result.detail = "league";
            return result;
        }
    }
    vector<Row> rows;
    for (const Team* team : registry.all()) {
        if (has_league && team->league != league) {
            continue;
        }
        i64 value = 0;
        if (!metric_value(*team, metric, value)) {
            continue;
        }
        if (value >= low && (!has_high || value <= high)) {
            rows.emplace_back(team->name, value);
        }
    }
    sort(rows.begin(), rows.end(), row_less);
    result.lines.push_back("FILTER metric=" + metric + " count=" + to_string(rows.size()));
    for (const auto& row : rows) {
        result.lines.push_back("FILTERED team=" + row.first + " value=" + to_string(row.second));
    }
    return result;
}

CommandResult leaderboard(const Registry& registry, const Command& command) {
    CommandResult result;
    if (argument(command, "metric") == nullptr) {
        result.status = Status::BadArg;
        result.detail = "metric";
        return result;
    }
    if (argument(command, "top") == nullptr) {
        result.status = Status::BadArg;
        result.detail = "top";
        return result;
    }
    for (const auto& item : command.args) {
        if (!allowed_key(item.first, {"metric", "top"})) {
            result.status = Status::BadArg;
            result.detail = item.first;
            return result;
        }
    }
    const string metric = *argument(command, "metric");
    if (!valid_metric(metric)) {
        result.status = Status::BadArg;
        result.detail = "metric";
        return result;
    }
    i64 top = 0;
    if (!decode_int(*argument(command, "top"), top)) {
        result.status = Status::BadArg;
        result.detail = "top";
        return result;
    }
    if (top < 1 || top > 20) {
        result.status = Status::Range;
        result.detail = "top";
        return result;
    }
    vector<Row> rows;
    for (const Team* team : registry.all()) {
        i64 value = 0;
        if (metric_value(*team, metric, value)) {
            rows.emplace_back(team->name, value);
        }
    }
    sort(rows.begin(), rows.end(), row_less);
    if (rows.size() > static_cast<size_t>(top)) {
        rows.resize(static_cast<size_t>(top));
    }
    result.lines.push_back("LEADERBOARD metric=" + metric + " count=" + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        result.lines.push_back("RANK pos=" + to_string(index + 1) + " team=" +
                               rows[index].first + " value=" + to_string(rows[index].second));
    }
    return result;
}

}  // namespace engine
