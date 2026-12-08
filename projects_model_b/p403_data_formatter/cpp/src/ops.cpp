#include "common.hpp"
using namespace std;
using namespace engine;

size_t OperationEngine::columnIndex(const Dataset &dataset, const string &text) {
    i64 index = decodeInt(text);
    if (index < 0 || static_cast<size_t>(index) >= dataset.columns.size()) fail("ARG");
    return static_cast<size_t>(index);
}

vector<string> OperationEngine::define(const Params &params) {
    requireKeys(params, {"id", "name", "cols"});
    vector<string> columns = decodeList(params.at("cols"), MAX_COLUMNS);
    Dataset dataset = buildDataset(params.at("id"), params.at("name"), columns);
    Dataset &stored = registry_.add(std::move(dataset));
    return {"OK DEFINE " + stored.id + " cols=" + to_string(stored.columns.size())};
}

vector<string> OperationEngine::append(const Params &params) {
    requireKeys(params, {"id", "vals"});
    Dataset &dataset = registry_.get(params.at("id"));
    vector<i64> values = decodeRow(params.at("vals"), dataset.columns.size());
    journalRecord(dataset, "APPEND");
    addRow(dataset, values);
    return {"OK APPEND " + dataset.id + " rows=" + to_string(dataset.rows.size())};
}

vector<string> OperationEngine::filter(const Params &params) {
    requireKeys(params, {"id", "col", "min", "max"});
    Dataset &dataset = registry_.get(params.at("id"));
    size_t column = columnIndex(dataset, params.at("col"));
    i64 low = decodeInt(params.at("min"));
    i64 high = decodeInt(params.at("max"));
    if (low > high) fail("ARG");
    vector<vector<i64>> kept = filterRows(dataset.rows, column, low, high);
    journalRecord(dataset, "FILTER");
    replaceRows(dataset, kept);
    return {"OK FILTER " + dataset.id + " kept=" + to_string(kept.size())};
}

vector<string> OperationEngine::format(const Params &params) {
    requireKeys(params, {"id", "action"}, {"col"});
    Dataset &dataset = registry_.get(params.at("id"));
    string action = params.at("action");
    vector<vector<i64>> rows;
    if (action == "sort") {
        if (params.count("col") == 0) fail("ARG");
        rows = sortRows(dataset.rows, columnIndex(dataset, params.at("col")));
    } else if (action == "dedupe") {
        if (params.count("col") != 0) fail("ARG");
        rows = dedupeRows(dataset.rows);
    } else if (action == "reverse") {
        if (params.count("col") != 0) fail("ARG");
        rows = reverseRows(dataset.rows);
    } else {
        fail("ARG");
    }
    journalRecord(dataset, "FORMAT");
    replaceRows(dataset, rows);
    return {"OK FORMAT " + dataset.id + " " + action + " rows=" + to_string(rows.size())};
}

vector<string> OperationEngine::rollback(const Params &params) {
    requireKeys(params, {"id", "steps"});
    Dataset &dataset = registry_.get(params.at("id"));
    i64 steps = decodeInt(params.at("steps"));
    if (steps < 0 || static_cast<size_t>(steps) > MAX_SNAPSHOTS) fail("ARG");
    i64 version = journalRollback(dataset, steps);
    return {"OK ROLLBACK " + dataset.id + " version=" + to_string(version)};
}

vector<string> OperationEngine::report(const Params &params) {
    requireKeys(params, {"id"});
    return renderReport(registry_.get(params.at("id")));
}

vector<string> OperationEngine::leaderboard(const Params &params) {
    requireKeys(params, {"metric", "top"});
    string metric = params.at("metric");
    if (metric != "sum" && metric != "rows" && metric != "unique") fail("ARG");
    i64 top = decodeInt(params.at("top"));
    if (top < 1 || top > 20) fail("ARG");
    vector<Ranked> ranked = rankTables(registry_.values(), metric, top);
    vector<string> lines;
    lines.push_back("LEADERBOARD metric=" + metric + " count=" + to_string(ranked.size()));
    for (size_t i = 0; i < ranked.size(); ++i) {
        lines.push_back("RANK pos=" + to_string(i + 1) + " id=" + ranked[i].id +
                        " value=" + to_string(ranked[i].value));
    }
    return lines;
}
