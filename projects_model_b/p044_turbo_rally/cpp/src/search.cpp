#include "common.hpp"
using namespace std;
using namespace engine;

static int compare_text(const string &left, const string &right) {
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

static i64 range_value(const Params &params, const string &key, i64 fallback) {
    auto found = params.find(key);
    return found == params.end() ? fallback : decode_int(found->second, 0, 999999);
}

static bool allowed_key(const string &key, const vector<string> &allowed) {
    return find(allowed.begin(), allowed.end(), key) != allowed.end();
}

static void sort_rows(Registry &registry, vector<Attempt> &rows, const string &sort, const string &order) {
    std::sort(rows.begin(), rows.end(), [&](const Attempt &left, const Attempt &right) {
        int cmp = 0;
        if (sort == "time") {
            int lrank = left.status == "finished" ? 0 : 1;
            int rrank = right.status == "finished" ? 0 : 1;
            if (lrank != rrank) return lrank < rrank;
            if (left.time_ms != right.time_ms) return left.time_ms < right.time_ms;
            cmp = compare_text(left.id, right.id);
            if (cmp != 0) return cmp < 0;
            if (left.stage != right.stage) return left.stage < right.stage;
            return left.weather < right.weather;
        }
        if (sort == "id") {
            cmp = compare_text(left.id, right.id);
            if (cmp != 0) return cmp < 0;
            if (left.stage != right.stage) return left.stage < right.stage;
            return left.weather < right.weather;
        }
        if (sort == "stage") {
            if (left.stage != right.stage) return left.stage < right.stage;
            if (left.time_ms != right.time_ms) return left.time_ms < right.time_ms;
            return compare_text(left.id, right.id) < 0;
        }
        const Vehicle *lc = registry.get(left.id);
        const Vehicle *rc = registry.get(right.id);
        cmp = compare_text(lc->klass, rc->klass);
        if (cmp != 0) return cmp < 0;
        cmp = compare_text(left.id, right.id);
        if (cmp != 0) return cmp < 0;
        return left.stage < right.stage;
    });
    if (order == "desc") {
        reverse(rows.begin(), rows.end());
    }
}

vector<string> engine::query(Registry &registry, const Params &params) {
    static const vector<string> allowed = {"class", "status", "stage", "weather",
        "min_time", "max_time", "sort", "order", "limit"};
    for (const auto &entry : params) {
        if (!allowed_key(entry.first, allowed)) throw LexError("BAD_KEY");
    }
    auto status_it = params.find("status");
    if (status_it != params.end() && status_it->second != "finished" && status_it->second != "dnf") {
        throw LexError("BAD_STATUS");
    }
    auto weather_it = params.find("weather");
    if (weather_it != params.end() && !is_weather(weather_it->second)) {
        throw LexError("BAD_WEATHER");
    }
    auto sort_it = params.find("sort");
    string sort = sort_it == params.end() ? "time" : sort_it->second;
    if (sort != "time" && sort != "id" && sort != "stage" && sort != "class") {
        throw LexError("BAD_SORT");
    }
    auto order_it = params.find("order");
    string order = order_it == params.end() ? "asc" : order_it->second;
    if (order != "asc" && order != "desc") throw LexError("BAD_ORDER");
    auto limit_it = params.find("limit");
    i64 limit = decode_int(limit_it == params.end() ? "20" : limit_it->second, 1, 100);
    bool have_range = params.count("min_time") != 0 || params.count("max_time") != 0;
    if (have_range && range_value(params, "min_time", 0) > range_value(params, "max_time", 999999)) {
        throw LexError("BAD_RANGE");
    }
    auto class_it = params.find("class");
    if (class_it != params.end() && !is_class(class_it->second)) throw LexError("BAD_CLASS");
    auto stage_it = params.find("stage");
    i64 stage_filter = stage_it == params.end() ? -1 : decode_int(stage_it->second, 1, 12);
    vector<Attempt> chosen;
    for (const Attempt &row : registry.results()) {
        const Vehicle *car = registry.get(row.id);
        if (car == nullptr) continue;
        if (class_it != params.end() && car->klass != class_it->second) continue;
        if (status_it != params.end() && row.status != status_it->second) continue;
        if (stage_filter >= 0 && row.stage != stage_filter) continue;
        if (weather_it != params.end() && row.weather != weather_it->second) continue;
        if (have_range && row.status != "finished") continue;
        if (params.count("min_time") != 0 && row.time_ms < range_value(params, "min_time", 0)) continue;
        if (params.count("max_time") != 0 && row.time_ms > range_value(params, "max_time", 999999)) continue;
        chosen.push_back(row);
    }
    size_t total = chosen.size();
    sort_rows(registry, chosen, sort, order);
    size_t shown = total < static_cast<size_t>(limit) ? total : static_cast<size_t>(limit);
    vector<string> lines;
    lines.push_back("RESULT count=" + to_string(shown) + " total=" + to_string(total));
    for (size_t index = 0; index < shown; ++index) {
        const Attempt &row = chosen[index];
        const Vehicle *car = registry.get(row.id);
        lines.push_back("ROW id=" + row.id + " class=" + car->klass
            + " stage=" + to_string(row.stage) + " weather=" + row.weather
            + " status=" + row.status + " time_ms=" + to_string(row.time_ms)
            + " wear=" + to_string(row.wear));
    }
    return lines;
}

vector<string> engine::leaderboard(Registry &registry, const Params &params) {
    static const vector<string> allowed = {"stage", "class", "weather", "limit"};
    for (const auto &entry : params) {
        if (!allowed_key(entry.first, allowed)) throw LexError("BAD_KEY");
    }
    if (params.count("stage") == 0) throw LexError("SYNTAX");
    i64 stage = decode_int(params.at("stage"), 1, 12);
    auto limit_it = params.find("limit");
    i64 limit = decode_int(limit_it == params.end() ? "10" : limit_it->second, 1, 100);
    auto weather_it = params.find("weather");
    if (weather_it != params.end() && !is_weather(weather_it->second)) {
        throw LexError("BAD_WEATHER");
    }
    auto class_it = params.find("class");
    unordered_map<string, i64> best;
    for (const Attempt &row : registry.results()) {
        if (row.stage != stage || row.status != "finished") continue;
        const Vehicle *car = registry.get(row.id);
        if (class_it != params.end() && car->klass != class_it->second) continue;
        if (weather_it != params.end() && row.weather != weather_it->second) continue;
        auto found = best.find(row.id);
        if (found == best.end() || row.time_ms < found->second) best[row.id] = row.time_ms;
    }
    vector<pair<i64, string>> entries;
    for (const auto &entry : best) entries.push_back(make_pair(entry.second, entry.first));
    sort(entries.begin(), entries.end());
    size_t shown = entries.size() < static_cast<size_t>(limit) ? entries.size() : static_cast<size_t>(limit);
    vector<string> lines;
    lines.push_back("LEADERBOARD stage=" + to_string(stage) + " entries=" + to_string(entries.size()));
    for (size_t index = 0; index < shown; ++index) {
        lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + entries[index].second
            + " time_ms=" + to_string(entries[index].first));
    }
    return lines;
}
