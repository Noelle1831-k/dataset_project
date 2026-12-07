#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
OperationEngine *ops = nullptr;
Registry *state = nullptr;
JournalLog *history = nullptr;

void emit(const string &line) { cout << line << '\n'; }

bool decode_filters(const map<string, string> &fields, FilterSet &filters, string &error) {
    if (unknown_keys(fields, {"owner", "terrain", "status", "min_garrison"})) {
        error = "ERR ARG";
        return false;
    }
    auto owner = fields.find("owner");
    if (owner != fields.end()) {
        if (!parse_identifier(owner->second, error)) return false;
        filters.has_owner = true;
        filters.owner = owner->second;
    }
    auto terrain = fields.find("terrain");
    if (terrain != fields.end()) {
        const set<string> terrains = {"plains", "hills", "forest", "fortress"};
        if (terrains.count(terrain->second) == 0U) { error = "ERR ARG"; return false; }
        filters.has_terrain = true;
        filters.terrain = terrain->second;
    }
    auto status = fields.find("status");
    if (status != fields.end()) {
        if (status->second != "neutral" && status->second != "held") { error = "ERR ARG"; return false; }
        filters.has_status = true;
        filters.status = status->second;
    }
    auto minimum = fields.find("min_garrison");
    if (minimum != fields.end()) {
        i64 value = 0;
        if (!parse_integer(minimum->second, 0, 999, value, error)) return false;
        filters.has_min_garrison = true;
        filters.min_garrison = value;
    }
    return true;
}

bool dispatch(const Request &request) {
    if (!request.error.empty()) { emit(request.error); return false; }
    if (request.verb.empty()) return false;
    if (request.verb == "EXIT" || request.verb == "QUIT") {
        if (!request.fields.empty()) { emit("ERR ARG"); return false; }
        return true;
    }
    if (request.verb == "INIT") {
        if (unknown_keys(request.fields, {"provinces"}) || missing_keys(request.fields, {"provinces"})) {
            emit("ERR ARG"); return false;
        }
        Mutation result = ops->initialize(request.fields.at("provinces"));
        if (!result.error.empty()) emit(result.error);
        else emit("OK INIT provinces=" + to_string(result.provinces) + " turn=" + to_string(result.turn));
        return false;
    }
    if (request.verb == "REGISTER") {
        if (unknown_keys(request.fields, {"army", "owner", "strength"}) ||
            missing_keys(request.fields, {"army", "owner", "strength"})) {
            emit("ERR ARG"); return false;
        }
        Mutation result = ops->register_army(request.fields.at("army"), request.fields.at("owner"),
                                             request.fields.at("strength"));
        if (!result.error.empty()) emit(result.error);
        else emit("OK REGISTER army=" + result.army + " owner=" + result.owner +
                  " strength=" + to_string(result.strength) + " turn=" + to_string(result.turn));
        return false;
    }
    if (request.verb == "ACT") {
        if (unknown_keys(request.fields, {"army", "target"}) ||
            missing_keys(request.fields, {"army", "target"})) {
            emit("ERR ARG"); return false;
        }
        Mutation result = ops->act(request.fields.at("army"), request.fields.at("target"));
        if (!result.error.empty()) emit(result.error);
        else emit("OK ACT army=" + result.army + " target=" + result.target + " result=" + result.result +
                  " owner=" + result.province_owner + " garrison=" + to_string(result.garrison) +
                  " strength=" + to_string(result.strength) + " turn=" + to_string(result.turn));
        return false;
    }
    if (request.verb == "ROLLBACK") {
        if (unknown_keys(request.fields, {"steps"}) || missing_keys(request.fields, {"steps"})) {
            emit("ERR ARG"); return false;
        }
        i64 steps = 0;
        string error;
        if (!parse_integer(request.fields.at("steps"), 1, 12, steps, error)) { emit(error); return false; }
        int depth = 0;
        string failure = history->rollback(*state, static_cast<int>(steps), depth);
        if (!failure.empty()) emit(failure);
        else emit("OK ROLLBACK steps=" + to_string(steps) + " entries=" + to_string(depth) +
                  " turn=" + to_string(state->turn));
        return false;
    }
    if (request.verb == "FILTER") {
        if (!state->initialized) { emit("ERR STATE"); return false; }
        FilterSet filters;
        string error;
        if (!decode_filters(request.fields, filters, error)) { emit(error); return false; }
        vector<Province> selected = filter_provinces(*state, filters);
        emit("OK FILTER count=" + to_string(selected.size()));
        for (const Province &province : selected) emit(render_province(province));
        return false;
    }
    if (request.verb == "REPORT") {
        if (!state->initialized) { emit("ERR STATE"); return false; }
        if (unknown_keys(request.fields, {"top"})) { emit("ERR ARG"); return false; }
        string raw = "0";
        auto found = request.fields.find("top");
        if (found != request.fields.end()) raw = found->second;
        i64 top = 0;
        string error;
        if (!parse_integer(raw, 0, 12, top, error)) { emit(error); return false; }
        vector<OwnerRank> rankings = collect_rankings(*state);
        vector<i64> scores;
        for (const OwnerRank &row : rankings) scores.push_back(row.score);
        Summary summary = summarize_scores(scores);
        emit(report_header(state->totals(), rankings.size(), summary));
        vector<OwnerRank> shown = apply_top(rankings, top);
        for (size_t i = 0; i < shown.size(); ++i) emit(render_rank(static_cast<int>(i + 1U), shown[i]));
        return false;
    }
    emit("ERR CMD");
    return false;
}
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine{registry, journal};
    state = &registry;
    history = &journal;
    ops = &engine;
    string line;
    while (getline(cin, line)) {
        if (dispatch(parse_request(line))) break;
    }
    return 0;
}
