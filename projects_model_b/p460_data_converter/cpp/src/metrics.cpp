#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Status resolveIntColumn(Registry &registry, const string &id, const string &columnName,
                        const Dataset *&dataset, int &index) {
    dataset = registry.get(id);
    if (dataset == nullptr) return Status::NotFound;
    const Column *column = dataset->column(columnName);
    if (column == nullptr) return Status::NotFound;
    if (column->kind != "int") return Status::BadArg;
    if (dataset->rows.empty()) return Status::Empty;
    for (size_t i = 0; i < dataset->cols.size(); ++i) {
        if (dataset->cols[i].name == column->name) {
            index = static_cast<int>(i);
            break;
        }
    }
    return Status::Ok;
}
}

string engine::reportColumn(Registry &registry, const string &id, const string &columnName) {
    const Dataset *dataset = nullptr;
    int index = 0;
    const Status status = resolveIntColumn(registry, id, columnName, dataset, index);
    if (status == Status::NotFound) return "ERR NOT_FOUND";
    if (status == Status::BadArg) return "ERR TYPE";
    if (status == Status::Empty) return "ERR EMPTY";
    vector<i64> values;
    i64 total = 0;
    for (const vector<string> &row : dataset->rows) {
        i64 value = 0;
        parseIntToken(row[static_cast<size_t>(index)], value);
        values.push_back(value);
        total += value;
    }
    sort(values.begin(), values.end());
    const size_t n = values.size();
    const i64 mean = truncDiv(total, static_cast<i64>(n));
    const i64 median = values[(n - 1) / 2];
    const size_t p90Index = static_cast<size_t>((90 * static_cast<i64>(n) + 99) / 100 - 1);
    const i64 p90 = values[p90Index];
    return "STAT id=" + id + " col=" + columnName + " count=" + to_string(n)
        + " sum=" + to_string(total) + " min=" + to_string(values.front())
        + " max=" + to_string(values.back()) + " mean=" + to_string(mean)
        + " median=" + to_string(median) + " p90=" + to_string(p90);
}
