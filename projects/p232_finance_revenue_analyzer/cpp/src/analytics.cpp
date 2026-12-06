#include "app.hpp"

using namespace std;

long long medianOf(vector<long long> values) {
    if (values.empty()) {
        return 0;
    }
    sort(values.begin(), values.end());
    size_t size = values.size();
    size_t middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

vector<CatRow> categoryTotals(Store &store) {
    vector<CatRow> rows;
    for (size_t i = 0; i < store.sources.size(); i += 1) {
        const Source &source = store.sources[i];
        bool found = false;
        for (size_t j = 0; j < rows.size(); j += 1) {
            if (rows[j].name == source.category) {
                rows[j].total += source.total;
                rows[j].count += 1;
                found = true;
                break;
            }
        }
        if (!found) {
            CatRow row = {source.category, source.total, 1};
            rows.push_back(row);
        }
    }
    sort(rows.begin(), rows.end(), [](const CatRow &left, const CatRow &right) {
        return left.name < right.name;
    });
    return rows;
}

static vector<string> buildStats(Store &store) {
    vector<string> lines;
    vector<Source> rows = gatherSources(store, "", false);
    if (rows.empty()) {
        lines.push_back("NONE");
        return lines;
    }
    long long size = static_cast<long long>(rows.size());
    long long total = 0;
    long long target = 0;
    long long over = 0;
    long long under = 0;
    long long met = 0;
    vector<long long> values;
    for (size_t i = 0; i < rows.size(); i += 1) {
        const Source &source = rows[i];
        total += source.total;
        target += source.target;
        values.push_back(source.total);
        if (source.total > source.target) {
            over += 1;
        } else if (source.total < source.target) {
            under += 1;
        } else {
            met += 1;
        }
    }
    lines.push_back("COUNT " + to_string(size));
    lines.push_back("TOTAL " + to_string(total));
    lines.push_back("TARGET " + to_string(target));
    lines.push_back("GAP " + to_string(total - target));
    lines.push_back("MEAN " + to_string(total / size));
    lines.push_back("MEDIAN " + to_string(medianOf(values)));
    lines.push_back("OVER " + to_string(over));
    lines.push_back("UNDER " + to_string(under));
    lines.push_back("MET " + to_string(met));
    vector<CatRow> cats = categoryTotals(store);
    string bestName = "";
    long long bestSum = 0;
    for (size_t i = 0; i < cats.size(); i += 1) {
        const CatRow &row = cats[i];
        lines.push_back("CAT " + row.name + " " + to_string(row.total) + " " + to_string(row.count));
        if (row.total > bestSum || (row.total == bestSum && (bestName.empty() || row.name < bestName))) {
            bestName = row.name;
            bestSum = row.total;
        }
    }
    lines.push_back("BEST " + bestName + " " + to_string(bestSum));
    return lines;
}

vector<string> statsLines(Store &store) {
    return buildStats(store);
}
