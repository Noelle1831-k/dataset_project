#include "app.hpp"

using namespace std;

History::History(int cap) {
    limit = cap;
}

void History::push(const Snapshot &snap) {
    if ((int)stack.size() >= limit) {
        stack.erase(stack.begin());
    }
    stack.push_back(snap);
}

int History::depth() const {
    return (int)stack.size();
}

bool History::pop(Snapshot &out) {
    if (stack.empty()) {
        return false;
    }
    out = stack.back();
    stack.pop_back();
    return true;
}

vector<string> doUndo(Store &st, History &hist, const vector<string> &toks) {
    if (toks.size() != 1) {
        return vector<string>{err("ARGS")};
    }
    Snapshot snap;
    if (!hist.pop(snap)) {
        return vector<string>{err("NO_UNDO")};
    }
    st.restore(snap);
    return vector<string>{"OK UNDO " + to_string(st.tick)};
}
