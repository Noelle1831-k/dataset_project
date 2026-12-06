#include "app.h"

long long journal_pending(Store *store) {
    return (long long)store->jcount;
}

static void restore(Store *store, const Action *action) {
    if (action->kind == SK_KIND_ADD) {
        store_remove(store, action->star.sid);
        return;
    }
    if (action->kind == SK_KIND_DEL) {
        store_add(store, &action->star);
        return;
    }
    if (action->kind == SK_KIND_UPDATE) {
        int index = store_find(store, action->previous.sid);
        if (index >= 0) {
            store->stars[index] = action->previous;
        } else {
            store_add(store, &action->previous);
        }
    }
}

long long undo_journal(Store *store, long long count) {
    long long applied = 0;
    while (applied < count && store->jcount > 0) {
        store->jcount -= 1;
        Action action = store->journal[store->jcount];
        restore(store, &action);
        applied += 1;
    }
    return applied;
}
