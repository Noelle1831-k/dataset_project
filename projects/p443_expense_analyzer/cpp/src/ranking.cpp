#include "app.hpp"

using namespace std;

bool rowLess(const Row &a, const Row &b) {
    if (a.spend != b.spend) {
        return a.spend > b.spend;
    }
    return a.name < b.name;
}

void sortRows(vector<Row> &rows) {
    stable_sort(rows.begin(), rows.end(), rowLess);
}

vector<Row> topK(const vector<Row> &rows, int k) {
    vector<Row> ordered = rows;
    sortRows(ordered);
    if (k <= 0) {
        return vector<Row>();
    }
    if ((size_t)k >= ordered.size()) {
        return ordered;
    }
    vector<Row> out;
    for (int i = 0; i < k; i++) {
        out.push_back(ordered[(size_t)i]);
    }
    return out;
}

vector<Row> categoryRank(const Store &st, int k) {
    vector<Row> rows = categoryRows(st);
    return topK(rows, k);
}

Row bestRow(const vector<Row> &rows) {
    Row best;
    best.name = "";
    best.spend = -1;
    best.budget = 0;
    best.delta = 0;
    for (size_t i = 0; i < rows.size(); i++) {
        const Row &row = rows[i];
        if (row.spend > best.spend) {
            best = row;
        } else if (row.spend == best.spend && row.name < best.name) {
            best = row;
        }
    }
    return best;
}

vector<Row> insertionSortRows(const vector<Row> &rows) {
    vector<Row> out;
    for (size_t i = 0; i < rows.size(); i++) {
        Row row = rows[i];
        size_t pos = out.size();
        size_t j = 0;
        while (j < out.size()) {
            if (out[j].spend < row.spend) {
                pos = j;
                break;
            }
            if (out[j].spend == row.spend && out[j].name > row.name) {
                pos = j;
                break;
            }
            j++;
        }
        out.insert(out.begin() + (long)pos, row);
    }
    return out;
}
