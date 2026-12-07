#include "app.hpp"

using namespace std;

namespace {

string err(const string &code) {
    return "ERR " + code;
}

void undo_place(Store &store, const Entry &entry) {
    map<string, Piece>::iterator it = store.pieces.find(entry.pid);
    if (it == store.pieces.end()) {
        return;
    }
    Piece &piece = it->second;
    if (piece.pr >= 0) {
        store.unplace(piece);
    }
    if (entry.pr < 0) {
        return;
    }
    if (store.is_free(entry.pr, entry.pc)) {
        store.place_at(piece, entry.pr, entry.pc);
    }
}

}  // namespace

void record(Store &store, const Entry &entry) {
    store.history.push_back(entry);
}

vector<string> cmd_undo(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    long long count = 0;
    if (!parse_int(tokens[1], count)) {
        return vector<string>{err("ARGS")};
    }
    if (count < 1) {
        return vector<string>{err("RANGE")};
    }
    if (store.history.empty()) {
        return vector<string>{err("NO_HISTORY")};
    }
    long long steps = count;
    if (steps > static_cast<long long>(store.history.size())) {
        steps = static_cast<long long>(store.history.size());
    }
    int done = 0;
    while (done < steps) {
        Entry entry = store.history.back();
        store.history.pop_back();
        if (entry.kind == "add") {
            bool found = false;
            store.detach(entry.pid, found);
        } else if (entry.kind == "place") {
            undo_place(store, entry);
        } else if (entry.kind == "turn") {
            map<string, Piece>::iterator it = store.pieces.find(entry.pid);
            if (it != store.pieces.end()) {
                it->second.rot = entry.rot;
            }
        } else if (entry.kind == "remove") {
            store.restore_piece(entry.snap);
        }
        done += 1;
    }
    return vector<string>{"OK UNDO " + to_string(done)};
}
