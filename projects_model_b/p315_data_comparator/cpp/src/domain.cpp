#include "common.hpp"

using namespace std;
namespace engine {

Dataset dom_make_dataset(const string& ident, int ncols) {
    Dataset dataset;
    dataset.ident = ident;
    dataset.ncols = ncols;
    return dataset;
}

bool dom_has_row(const Dataset& dataset, const string& rowId) {
    return dataset.rows.find(rowId) != dataset.rows.end();
}

const vector<i64>* dom_get_row(const Dataset& dataset, const string& rowId) {
    const auto found = dataset.rows.find(rowId);
    if (found == dataset.rows.end()) {
        return nullptr;
    }
    return &found->second;
}

vector<string> dom_ordered_ids(const Dataset& dataset) {
    vector<string> ids;
    ids.reserve(dataset.rows.size());
    for (const auto& entry : dataset.rows) {
        ids.push_back(entry.first);
    }
    return ids;
}

string dom_encode_row(const vector<i64>& values) {
    string encoded;
    for (size_t index = 0; index < values.size(); index += 1) {
        if (index > 0) {
            encoded.push_back(',');
        }
        encoded += to_string(values[index]);
    }
    return encoded;
}

bool dom_same_values(const vector<i64>& left, const vector<i64>& right) {
    if (left.size() != right.size()) {
        return false;
    }
    for (size_t index = 0; index < left.size(); index += 1) {
        if (left[index] != right[index]) {
            return false;
        }
    }
    return true;
}

}
