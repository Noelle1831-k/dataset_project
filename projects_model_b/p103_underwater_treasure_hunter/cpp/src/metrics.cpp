#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::mean_floor(const vector<i64> &values) {
    i64 total = 0;
    for (i64 value : values) { total += value; }
    return values.empty() ? 0 : total / static_cast<i64>(values.size());
}

static string summary_line(const Expedition &state) {
    vector<i64> values;
    i64 best = 0;
    for (const Artifact &item : state.finds) { values.push_back(item.value); }
    for (const RunRecord &run : state.runs) { best = max(best, run.score); }
    i64 maximum = values.empty() ? 0 : *max_element(values.begin(), values.end());
    return "METRICS finds=" + to_string(values.size()) + " collected=" +
           to_string(collected_count(state.finds)) + " mean_value=" + to_string(mean_floor(values)) +
           " max_value=" + to_string(maximum) + " runs=" + to_string(state.runs.size()) +
           " best=" + to_string(best);
}

static string state_line(const Expedition &state) {
    return "STATE turn=" + to_string(state.turn) + " status=" + state.status + " site=" + state.site +
           " depth=" + to_string(state.depth) + " oxygen=" + to_string(state.oxygen) + " capacity=" +
           to_string(state.capacity) + " cargo_count=" + to_string(state.cargo_count) +
           " cargo_weight=" + to_string(state.cargo_weight) + " cargo_value=" +
           to_string(state.cargo_value) + " finds=" + to_string(state.finds.size()) +
           " runs=" + to_string(state.runs.size());
}

vector<string> engine::render_report(Operations &engine, const vector<string> &args) {
    if (!engine.state().initialized) { return {"ERR INIT"}; }
    ParseResult parsed = parse_kv(args);
    if (!parsed.ok) { return {"ERR ARG " + parsed.bad}; }
    string extra = reject_extra(parsed.fields, {"min_value", "top"});
    if (!extra.empty()) { return {"ERR ARG " + extra}; }
    i64 min_value = 0, limit = 0;
    if (!field_int(parsed.fields, "min_value", 0, 0, 1000000000, min_value) ||
        !field_int(parsed.fields, "top", 3, 1, 10, limit)) { return {"ERR ARG report"}; }
    Expedition &state = engine.state();
    vector<string> lines = {state_line(state), summary_line(state)};
    for (const Artifact &item : top_artifacts(state.finds, min_value, limit)) {
        lines.push_back("ARTIFACT id=" + to_string(item.id) + " type=" + item.kind + " site=" +
                        item.site + " weight=" + to_string(item.weight) + " value=" +
                        to_string(item.value) + " collected=" + (item.collected ? "1" : "0"));
    }
    i64 rank = 1;
    for (const RunRecord &run : top_runs(state.runs, limit)) {
        lines.push_back("RANK rank=" + to_string(rank) + " run=" + to_string(run.run) +
                        " score=" + to_string(run.score));
        rank += 1;
    }
    lines.push_back("END");
    return lines;
}
