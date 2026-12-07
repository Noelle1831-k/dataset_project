#include "app.hpp"

void history_push(Buffer *b) {
    Snapshot snap;
    snap.lines = b->lines;
    snap.rev = b->rev;
    b->stack.push_back(snap);
    while ((int)b->stack.size() > MAX_HISTORY) {
        b->stack.erase(b->stack.begin());
    }
}

bool undo_buffer(Engine &e, const std::string &bid, long long n,
                 std::string &code, long long &rev, long long &count) {
    Buffer *b = get_buffer(e, bid);
    if (b == NULL) {
        code = "NO_BUF";
        return false;
    }
    if (n < 1 || n > MAX_HISTORY) {
        code = "RANGE";
        return false;
    }
    if (n > (long long)b->stack.size()) {
        code = "NO_HISTORY";
        return false;
    }
    long long step = 0;
    while (step < n) {
        Snapshot snap = b->stack.back();
        b->stack.pop_back();
        b->lines = snap.lines;
        b->rev = snap.rev;
        step += 1;
    }
    rev = b->rev;
    count = (long long)b->lines.size();
    code = "";
    return true;
}
