#include "app.hpp"

using namespace std;

static const size_t HISTORY_LIMIT = 64;

void history_push(History &h, const Store &st) {
    h.stack.push_back(clone_store(st));
    while (h.stack.size() > HISTORY_LIMIT) {
        h.stack.erase(h.stack.begin());
    }
}

bool history_undo(History &h, Store &st) {
    if (h.stack.empty()) {
        return false;
    }
    Store snap = h.stack.back();
    h.stack.pop_back();
    st.mods = snap.mods;
    st.order = snap.order;
    st.edges = snap.edges;
    return true;
}
