#include "app.hpp"

using namespace std;

long long journalPending(const Store &store) {
    return static_cast<long long>(store.journal.size());
}

static bool restore(Store &store, const Action &action) {
    if (action.kind == "ADD") {
        storeDrop(store, action.star.sid);
        return true;
    }
    if (action.kind == "DEL") {
        storePut(store, action.star);
        return true;
    }
    if (action.kind == "UPDATE") {
        if (!action.hasPrevious) {
            return false;
        }
        storePut(store, action.previous);
        return true;
    }
    return false;
}

long long undoJournal(Store &store, long long count) {
    long long applied = 0;
    while (applied < count && !store.journal.empty()) {
        Action action = store.journal.back();
        store.journal.pop_back();
        if (!restore(store, action)) {
            continue;
        }
        applied += 1;
    }
    return applied;
}
