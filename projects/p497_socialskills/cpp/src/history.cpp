#include "app.hpp"

Snapshot::Snapshot() : uid(), present(false), user() {
}

Snapshot::Snapshot(const string &id, bool has, const User &value) : uid(id), present(has), user(value) {
}

History::History() : records(), limit(static_cast<size_t>(HISTORY_LIMIT)) {
}

void History::record(const string &uid, bool present, const User &user) {
    if (records.size() >= limit) {
        records.erase(records.begin());
    }
    records.push_back(Snapshot(uid, present, user));
}

int History::undo(Store &store, int count) {
    int done = 0;
    while (done < count && !records.empty()) {
        Snapshot last = records.back();
        records.pop_back();
        store.restore(last.uid, last.present, last.user);
        done += 1;
    }
    return done;
}

size_t History::depth() const {
    return records.size();
}
