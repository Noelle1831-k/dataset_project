#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> checkColumns(const vector<string> &columns) {
    if (columns.empty() || columns.size() > MAX_COLUMNS) fail("ARG");
    set<string> seen;
    for (const string &column : columns) {
        if (!validColumn(column) || !seen.insert(column).second) fail("ARG");
    }
    return columns;
}

Dataset engine::buildDataset(const string &id, const string &name,
                             const vector<string> &columns) {
    if (!validIdentity(id) || !validIdentity(name)) fail("ARG");
    Dataset dataset;
    dataset.id = id;
    dataset.name = name;
    dataset.columns = checkColumns(columns);
    dataset.rows = {};
    dataset.version = 1;
    return dataset;
}

void engine::addRow(Dataset &dataset, const vector<i64> &values) {
    if (values.size() != dataset.columns.size()) fail("ARG");
    dataset.rows.push_back(values);
    dataset.version += 1;
}

void engine::replaceRows(Dataset &dataset, const vector<vector<i64>> &rows) {
    vector<vector<i64>> checked;
    checked.reserve(rows.size());
    for (const vector<i64> &row : rows) {
        if (row.size() != dataset.columns.size()) fail("ARG");
        checked.push_back(row);
    }
    dataset.rows = std::move(checked);
    dataset.version += 1;
}

vector<vector<i64>> engine::copyRows(const vector<vector<i64>> &rows) {
    vector<vector<i64>> copy;
    copy.reserve(rows.size());
    for (const vector<i64> &row : rows) copy.push_back(row);
    return copy;
}
