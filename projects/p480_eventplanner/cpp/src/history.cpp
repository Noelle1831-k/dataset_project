#include "app.hpp"

using namespace std;

static const int MAX_HISTORY = 128;

History new_history() {
    History hist;
    hist.limit = MAX_HISTORY;
    hist.stack.clear();
    return hist;
}

void hist_push(History &hist, const Store &store) {
    if (hist.limit <= 0) {
        hist.limit = MAX_HISTORY;
    }
    if (static_cast<int>(hist.stack.size()) >= hist.limit) {
        hist.stack.erase(hist.stack.begin());
    }
    hist.stack.push_back(store);
}

bool hist_undo(History &hist, Store &store) {
    if (hist.stack.empty()) {
        return false;
    }
    store = hist.stack.back();
    hist.stack.pop_back();
    return true;
}

vector<string> cmd_undo(Store &store, History &hist) {
    if (!hist_undo(hist, store)) {
        return {"ERR UNDO_EMPTY"};
    }
    return {"OK UNDO"};
}
