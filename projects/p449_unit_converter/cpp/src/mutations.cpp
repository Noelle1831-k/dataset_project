#include "app.hpp"

using namespace std;

string checkUnitArgs(long long factor, long long offset) {
    if (factor < FACTOR_MIN || factor > FACTOR_MAX) {
        return "ERR RANGE";
    }
    if (offset < -OFFSET_ABS || offset > OFFSET_ABS) {
        return "ERR RANGE";
    }
    return "";
}

string defineUnit(Store &store, const string &name, const string &dim,
                  long long factor, long long offset) {
    string bad = checkUnitArgs(factor, offset);
    if (!bad.empty()) {
        return bad;
    }
    if (store.exists(name)) {
        return "ERR DUPLICATE";
    }
    store.insert(name, dim, factor, offset, false);
    return "OK DEFINED " + name;
}

string removeUnit(Store &store, const string &name) {
    if (!store.exists(name)) {
        return "ERR UNKNOWN_UNIT";
    }
    if (store.isBuiltin(name)) {
        return "ERR BUILTIN";
    }
    Unit dropped;
    store.remove(name, &dropped);
    return "OK REMOVED " + name;
}

bool convertValue(Store &store, long long value, const string &src,
                  const string &dst, long long *out, string *err) {
    if (value > VALUE_MAX || value < -VALUE_MAX) {
        *err = "ERR RANGE";
        return false;
    }
    Unit *a = store.get(src);
    Unit *b = store.get(dst);
    if (a == NULL || b == NULL) {
        *err = "ERR UNKNOWN_UNIT";
        return false;
    }
    if (a->dim != b->dim) {
        *err = "ERR DIM_MISMATCH";
        return false;
    }
    long long base = a->factor * value + a->offset;
    long long delta = base - b->offset;
    bool ok = false;
    long long result = scaledDiv(delta, b->factor, &ok);
    if (!ok) {
        *err = "ERR RANGE";
        return false;
    }
    *out = result;
    return true;
}

bool batchValues(Store &store, const string &src, const string &dst,
                 const vector<long long> &values, vector<long long> *results,
                 string *err) {
    if (values.empty()) {
        *err = "ERR EMPTY_BATCH";
        return false;
    }
    vector<long long> outs;
    for (size_t i = 0; i < values.size(); i += 1) {
        long long out = 0;
        string step = "";
        if (!convertValue(store, values[i], src, dst, &out, &step)) {
            *err = step;
            return false;
        }
        outs.push_back(out);
    }
    *results = outs;
    return true;
}
