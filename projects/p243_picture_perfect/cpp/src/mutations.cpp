#include "app.hpp"

using namespace std;

namespace {

string err(const string &code) {
    return "ERR " + code;
}

}  // namespace

vector<string> cmd_init(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>{err("ARGS")};
    }
    long long rows = 0;
    long long cols = 0;
    if (!parse_int(tokens[1], rows) || !parse_int(tokens[2], cols)) {
        return vector<string>{err("ARGS")};
    }
    if (rows < 1 || rows > 12 || cols < 1 || cols > 12) {
        return vector<string>{err("RANGE")};
    }
    store.reset();
    store.rows = static_cast<int>(rows);
    store.cols = static_cast<int>(cols);
    store.initialized = true;
    return vector<string>{"OK INIT " + to_string(store.rows) + " " + to_string(store.cols)};
}

vector<string> cmd_add(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 6) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    const string &pid = tokens[1];
    if (!is_ident(pid)) {
        return vector<string>{err("ARGS")};
    }
    long long trow = 0;
    long long tcol = 0;
    long long rot = 0;
    long long tone = 0;
    if (!parse_int(tokens[2], trow) || !parse_int(tokens[3], tcol) ||
        !parse_int(tokens[4], rot) || !parse_int(tokens[5], tone)) {
        return vector<string>{err("ARGS")};
    }
    if (trow < 0 || trow >= store.rows || tcol < 0 || tcol >= store.cols) {
        return vector<string>{err("RANGE")};
    }
    if (rot < 0 || rot > 3 || tone < 0 || tone > 99) {
        return vector<string>{err("RANGE")};
    }
    if (store.pieces.find(pid) != store.pieces.end()) {
        return vector<string>{err("DUP_ID")};
    }
    if (static_cast<int>(store.pieces.size()) >= store.capacity()) {
        return vector<string>{err("FULL")};
    }
    Piece piece;
    piece.pid = pid;
    piece.trow = static_cast<int>(trow);
    piece.tcol = static_cast<int>(tcol);
    piece.base = static_cast<int>(rot);
    piece.rot = static_cast<int>(rot);
    piece.tone = static_cast<int>(tone);
    store.attach(piece);
    Entry entry;
    entry.kind = "add";
    entry.pid = pid;
    record(store, entry);
    return vector<string>{"OK ADD " + pid};
}

vector<string> cmd_place(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    const string &pid = tokens[1];
    long long row = 0;
    long long col = 0;
    if (!parse_int(tokens[2], row) || !parse_int(tokens[3], col)) {
        return vector<string>{err("ARGS")};
    }
    if (row < 0 || row >= store.rows || col < 0 || col >= store.cols) {
        return vector<string>{err("RANGE")};
    }
    map<string, Piece>::iterator it = store.pieces.find(pid);
    if (it == store.pieces.end()) {
        return vector<string>{err("NO_PIECE")};
    }
    Piece &piece = it->second;
    if (piece.pr == row && piece.pc == col) {
        return vector<string>{"OK PLACE " + pid + " " + to_string(row) + " " + to_string(col)};
    }
    string other = store.occupant(static_cast<int>(row), static_cast<int>(col));
    if (!other.empty() && other != pid) {
        return vector<string>{err("SLOT_TAKEN")};
    }
    Entry entry;
    entry.kind = "place";
    entry.pid = pid;
    entry.pr = piece.pr;
    entry.pc = piece.pc;
    record(store, entry);
    store.unplace(piece);
    store.place_at(piece, static_cast<int>(row), static_cast<int>(col));
    return vector<string>{"OK PLACE " + pid + " " + to_string(row) + " " + to_string(col)};
}

vector<string> cmd_turn(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    const string &pid = tokens[1];
    long long q = 0;
    if (!parse_int(tokens[2], q)) {
        return vector<string>{err("ARGS")};
    }
    if (q < -3 || q > 3) {
        return vector<string>{err("RANGE")};
    }
    map<string, Piece>::iterator it = store.pieces.find(pid);
    if (it == store.pieces.end()) {
        return vector<string>{err("NO_PIECE")};
    }
    Piece &piece = it->second;
    if (q == 0) {
        return vector<string>{"OK TURN " + pid + " " + to_string(piece.rot)};
    }
    Entry entry;
    entry.kind = "turn";
    entry.pid = pid;
    entry.rot = piece.rot;
    record(store, entry);
    int next = (piece.rot + static_cast<int>(q)) % 4;
    if (next < 0) {
        next += 4;
    }
    piece.rot = next;
    return vector<string>{"OK TURN " + pid + " " + to_string(piece.rot)};
}

vector<string> cmd_remove(Store &store, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return vector<string>{err("ARGS")};
    }
    if (!store.initialized) {
        return vector<string>{err("NO_BOARD")};
    }
    const string &pid = tokens[1];
    map<string, Piece>::iterator it = store.pieces.find(pid);
    if (it == store.pieces.end()) {
        return vector<string>{err("NO_PIECE")};
    }
    Piece snap = it->second;
    bool found = false;
    store.detach(pid, found);
    Entry entry;
    entry.kind = "remove";
    entry.pid = pid;
    entry.snap = snap;
    entry.has_snap = true;
    record(store, entry);
    return vector<string>{"OK REMOVE " + pid};
}
