#include "common.hpp"
using namespace std;
using namespace engine;

Engine::Engine(Repository& repository, Journal& journal)
    : repository_(repository), journal_(journal) {}

vector<string> Engine::add(const vector<string>& args) const {
    if (args.size() != 6) return {"ERR BAD_ARG"};
    const string& id = args[0];
    const string& from = args[1];
    const string& to = args[2];
    if (!(valid_name(id) && valid_name(from) && valid_name(to))) {
        return {"ERR BAD_ID"};
    }
    i64 distance = 0;
    i64 traffic = 0;
    i64 quality = 0;
    if (!parse_int(args[3], 1, 100000, distance)
            || !parse_int(args[4], 0, 100, traffic)
            || !parse_int(args[5], 0, 100, quality)) {
        return {"ERR BAD_ARG"};
    }
    if (repository_.find(id) != nullptr) return {"ERR DUP_ID"};
    const Road road = create_road(id, from, to, distance, traffic, quality);
    repository_.insert(road);
    journal_.record_add(road);
    return {"OK ADDED " + id};
}

vector<string> Engine::update(const vector<string>& args) const {
    if (args.size() < 2) return {"ERR BAD_ARG"};
    const string& id = args[0];
    if (!valid_name(id)) return {"ERR BAD_ID"};
    const Road* current = repository_.find(id);
    if (current == nullptr) return {"ERR NOT_FOUND"};
    map<string, string> fields;
    const vector<string> allowed{"distance", "traffic", "quality"};
    const Status decoded = decode_fields(
        vector<string>(args.begin() + 1, args.end()), allowed, fields);
    if (decoded != Status::Ok) return {"ERR " + status_code(decoded)};
    if (fields.empty()) return {"ERR BAD_ARG"};
    Road replacement = *current;
    const Road old = *current;
    for (const string& field : road_fields()) {
        const auto found = fields.find(field);
        if (found == fields.end()) continue;
        i64 low = 0;
        i64 high = 0;
        field_bounds(field, low, high);
        i64 value = 0;
        if (!parse_int(found->second, low, high, value)) return {"ERR BAD_ARG"};
        if (field == "distance") replacement.distance = value;
        else if (field == "traffic") replacement.traffic = value;
        else replacement.quality = value;
    }
    repository_.replace(replacement);
    journal_.record_update(old);
    return {"OK UPDATED " + id + " distance=" + to_string(replacement.distance)
        + " traffic=" + to_string(replacement.traffic)
        + " quality=" + to_string(replacement.quality)};
}

vector<string> Engine::remove(const vector<string>& args) const {
    if (args.size() != 1) return {"ERR BAD_ARG"};
    const string& id = args[0];
    if (!valid_name(id)) return {"ERR BAD_ID"};
    const Road* road = repository_.find(id);
    if (road == nullptr) return {"ERR NOT_FOUND"};
    const Road saved = *road;
    repository_.remove(id);
    journal_.record_remove(saved);
    return {"OK REMOVED " + id};
}

vector<string> Engine::inspect(const vector<string>& args) const {
    if (args.size() != 1) return {"ERR BAD_ARG"};
    const string& id = args[0];
    if (!valid_name(id)) return {"ERR BAD_ID"};
    const Road* road = repository_.find(id);
    if (road == nullptr) return {"ERR NOT_FOUND"};
    return {"OK INSPECT " + id + " from=" + road->from + " to=" + road->to
        + " distance=" + to_string(road->distance)
        + " traffic=" + to_string(road->traffic)
        + " quality=" + to_string(road->quality)};
}

vector<string> Engine::route(const vector<string>& args) const {
    if (args.size() != 3) return {"ERR BAD_ARG"};
    const string& from = args[0];
    const string& to = args[1];
    const string& mode = args[2];
    if (!(valid_name(from) && valid_name(to))) return {"ERR BAD_ID"};
    if (find(route_modes().begin(), route_modes().end(), mode) == route_modes().end()) {
        return {"ERR BAD_MODE"};
    }
    RouteResult result;
    if (!find_route(repository_, from, to, mode, result)) return {"ERR NO_ROUTE"};
    string path;
    for (size_t i = 0; i < result.nodes.size(); ++i) {
        if (i != 0) path += ">";
        path += result.nodes[i];
    }
    return {"OK ROUTE " + from + " " + to + " " + mode
        + " cost=" + to_string(result.cost)
        + " distance=" + to_string(result.distance)
        + " hops=" + to_string(result.hops)
        + " path=" + path};
}

vector<string> Engine::filter(const vector<string>& args) const {
    map<string, string> fields;
    const vector<string> allowed{"from", "to", "min_quality", "max_traffic", "limit"};
    const Status decoded = decode_fields(args, allowed, fields);
    if (decoded != Status::Ok) return {"ERR " + status_code(decoded)};
    FilterCriteria criteria;
    const auto from = fields.find("from");
    if (from != fields.end()) {
        if (!valid_name(from->second)) return {"ERR BAD_ID"};
        criteria.has_from = true;
        criteria.from_node = from->second;
    }
    const auto to = fields.find("to");
    if (to != fields.end()) {
        if (!valid_name(to->second)) return {"ERR BAD_ID"};
        criteria.has_to = true;
        criteria.to_node = to->second;
    }
    const auto min_quality = fields.find("min_quality");
    if (min_quality != fields.end()
            && !parse_int(min_quality->second, 0, 100, criteria.min_quality)) {
        return {"ERR BAD_ARG"};
    }
    const auto max_traffic = fields.find("max_traffic");
    if (max_traffic != fields.end()
            && !parse_int(max_traffic->second, 0, 100, criteria.max_traffic)) {
        return {"ERR BAD_ARG"};
    }
    const auto limit = fields.find("limit");
    if (limit != fields.end() && !parse_int(limit->second, 1, 50, criteria.limit)) {
        return {"ERR BAD_ARG"};
    }
    const vector<Road> rows = filter_roads(repository_, criteria);
    vector<string> lines{"OK FILTER count=" + to_string(rows.size())};
    for (const Road& road : rows) lines.push_back("ROAD " + render_road(road));
    return lines;
}

vector<string> Engine::leaderboard(const vector<string>& args) const {
    if (args.size() != 2) return {"ERR BAD_ARG"};
    const string& mode = args[0];
    if (find(rank_modes().begin(), rank_modes().end(), mode) == rank_modes().end()) {
        return {"ERR BAD_MODE"};
    }
    i64 limit = 0;
    if (!parse_int(args[1], 1, 50, limit)) return {"ERR BAD_ARG"};
    const vector<RankItem> ranked = engine::leaderboard(repository_, mode, limit);
    vector<string> lines{"OK LEADERBOARD " + mode + " count="
        + to_string(ranked.size())};
    for (size_t i = 0; i < ranked.size(); ++i) {
        const RankItem& item = ranked[i];
        lines.push_back("RANK " + to_string(i + 1) + " " + item.road.id
            + " score=" + to_string(item.score)
            + " quality=" + to_string(item.road.quality)
            + " traffic=" + to_string(item.road.traffic));
    }
    return lines;
}

vector<string> Engine::rollback(const vector<string>& args) {
    if (args.size() != 1) return {"ERR BAD_ARG"};
    i64 count = 0;
    if (!parse_int(args[0], 1, 1000, count)) return {"ERR BAD_ARG"};
    vector<JournalEntry> undone;
    const Status status = journal_.rewind(count, undone);
    if (status != Status::Ok) return {"ERR " + status_code(status)};
    for (const JournalEntry& entry : undone) {
        if (entry.kind == JournalKind::Add) repository_.remove(entry.road.id);
        else if (entry.kind == JournalKind::Remove) repository_.insert(entry.road);
        else repository_.replace(entry.road);
    }
    return {"OK ROLLBACK " + to_string(count) + " roads="
        + to_string(repository_.size())};
}

vector<string> Engine::report(const vector<string>& args) const {
    if (!args.empty()) return {"ERR BAD_ARG"};
    return {render_report(build_report(repository_))};
}
