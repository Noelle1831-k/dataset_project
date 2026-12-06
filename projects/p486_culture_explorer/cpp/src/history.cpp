#include "app.hpp"

using namespace std;

void History::record(const HistEntry &entry) {
    stack.push_back(entry);
}

int History::depth() const {
    return (int)stack.size();
}

vector<string> History::undo(Store &st) {
    if (stack.empty()) {
        return {"ERR NO_UNDO"};
    }
    HistEntry entry = stack.back();
    stack.pop_back();
    if (entry.op == 0) {
        st.remove(entry.id);
        return {"OK UNDO ADD " + entry.id};
    }
    if (entry.op == 1) {
        Item *rec = st.get(entry.id);
        if (rec != nullptr) {
            rec->score = entry.old;
        }
        return {"OK UNDO UPDATE " + entry.id};
    }
    if (entry.op == 2) {
        st.put(entry.rec);
        return {"OK UNDO DEL " + entry.id};
    }
    return {"ERR NO_UNDO"};
}
