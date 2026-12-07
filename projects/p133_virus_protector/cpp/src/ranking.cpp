#include "app.hpp"

#include <algorithm>

using namespace std;

bool comesBefore(const Threat &left, const Threat &right) {
    if (left.severity != right.severity) {
        return left.severity > right.severity;
    }
    if (left.size != right.size) {
        return left.size > right.size;
    }
    return left.ident < right.ident;
}

vector<Threat> rankThreats(vector<Threat> records) {
    sort(records.begin(), records.end(), comesBefore);
    return records;
}

vector<Threat> topK(vector<Threat> records, int limit) {
    if (limit <= 0) {
        return vector<Threat>();
    }
    vector<Threat> ordered = rankThreats(records);
    size_t wanted = static_cast<size_t>(limit);
    if (ordered.size() > wanted) {
        ordered.resize(wanted);
    }
    return ordered;
}
