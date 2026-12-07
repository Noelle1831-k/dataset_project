#include "app.hpp"

using namespace std;

namespace app {

string create_series(Store &store, int ident, const string &name,
                     const vector<int> &values) {
    if (store.find(ident) != nullptr) {
        return "DUPLICATE";
    }
    if (store.items.size() >= static_cast<size_t>(MAX_SERIES)) {
        return "LIMIT";
    }
    if (!store.create(ident, name, values)) {
        return "LIMIT";
    }
    return "";
}

bool set_value(Store &store, int ident, int pos, int value, SetInfo &info,
               string &error) {
    Series *series = store.find(ident);
    if (series == nullptr) {
        error = "NOT_FOUND";
        return false;
    }
    int length = static_cast<int>(series->length());
    if (pos < 0 || pos > length) {
        error = "RANGE";
        return false;
    }
    if (pos == length && length >= MAX_POINTS) {
        error = "LIMIT";
        return false;
    }
    info.pos = pos;
    info.old_len = length;
    info.old_value = 0;
    if (pos == length) {
        series->values.push_back(value);
    } else {
        info.old_value = series->values[pos];
        series->values[pos] = value;
    }
    return true;
}

bool delete_series(Store &store, int ident, Series &removed, string &error) {
    if (store.find(ident) == nullptr) {
        error = "NOT_FOUND";
        return false;
    }
    if (!store.take(ident, removed)) {
        error = "NOT_FOUND";
        return false;
    }
    return true;
}

}  // namespace app
