#include "app.hpp"

using namespace std;

static int dimOrder(const string &dim) {
    if (dim == "length") {
        return 0;
    } else if (dim == "mass") {
        return 1;
    } else if (dim == "volume") {
        return 2;
    } else if (dim == "temp") {
        return 3;
    } else if (dim == "time") {
        return 4;
    }
    return 99;
}

int dimRank(const string &dim) {
    return dimOrder(dim);
}

int compareUnits(const Unit &left, const Unit &right) {
    int ra = dimRank(left.dim);
    int rb = dimRank(right.dim);
    if (ra != rb) {
        return ra < rb ? -1 : 1;
    }
    if (left.factor != right.factor) {
        return left.factor < right.factor ? -1 : 1;
    }
    if (left.name == right.name) {
        return 0;
    }
    return left.name < right.name ? -1 : 1;
}

vector<Unit> sortUnits(const vector<Unit> &records) {
    vector<Unit> arr = records;
    int n = (int)arr.size();
    int i = 1;
    while (i < n) {
        Unit cur = arr[(size_t)i];
        int j = i - 1;
        while (j >= 0 && compareUnits(arr[(size_t)j], cur) > 0) {
            arr[(size_t)(j + 1)] = arr[(size_t)j];
            j -= 1;
        }
        arr[(size_t)(j + 1)] = cur;
        i += 1;
    }
    return arr;
}

vector<Unit> topFactors(const vector<Unit> &records, int k) {
    vector<Unit> ordered = sortUnits(records);
    vector<Unit> picked;
    int index = 0;
    while (index < (int)ordered.size() && (int)picked.size() < k) {
        picked.push_back(ordered[(size_t)index]);
        index += 1;
    }
    return picked;
}

void extremes(const vector<Unit> &records, long long *low, long long *high) {
    if (records.empty()) {
        *low = 0;
        *high = 0;
        return;
    }
    long long lo = records[0].factor;
    long long hi = records[0].factor;
    for (size_t i = 1; i < records.size(); i += 1) {
        if (records[i].factor < lo) {
            lo = records[i].factor;
        } else if (records[i].factor > hi) {
            hi = records[i].factor;
        }
    }
    *low = lo;
    *high = hi;
}

long long scaledDiv(long long num, long long den, bool *ok) {
    if (den <= 0) {
        *ok = false;
        return 0;
    }
    *ok = true;
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}
