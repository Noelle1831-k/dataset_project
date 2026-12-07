#include "app.hpp"

static bool ready_guard(Store &store, vector<string> &out) {
    if (!store.ready) {
        out.push_back("ERR INIT");
        return false;
    }
    return true;
}

vector<string> do_init(Store &store, History &hist, const vector<string> &tok) {
    vector<string> out;
    if (!arity(tok, 3)) {
        out.push_back("ERR ARG");
        return out;
    }
    int rooms = 0;
    if (!to_int_range(tok[1], 1, 40, rooms)) {
        out.push_back("ERR RANGE");
        return out;
    }
    int gold = 0;
    if (!to_int_range(tok[2], 0, 100000, gold)) {
        out.push_back("ERR RANGE");
        return out;
    }
    store.reset(rooms, gold);
    hist.clear();
    out.push_back("OK INIT " + to_string(rooms) + " " + to_string(gold));
    return out;
}

vector<string> do_add(Store &store, History &hist, const vector<string> &tok) {
    vector<string> out;
    if (!ready_guard(store, out)) {
        return out;
    }
    if (!arity(tok, 5)) {
        out.push_back("ERR ARG");
        return out;
    }
    int room = 0;
    if (!parse_room(tok[1], store.rooms, room)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (!is_kind(tok[2])) {
        out.push_back("ERR KIND");
        return out;
    }
    int difficulty = 0;
    if (!to_int_range(tok[3], 1, 100, difficulty)) {
        out.push_back("ERR RANGE");
        return out;
    }
    int reward = 0;
    if (!to_int_range(tok[4], 0, 5000, reward)) {
        out.push_back("ERR RANGE");
        return out;
    }
    hist.push("ADD", store.snapshot());
    out.push_back("OK ADD " + to_string(store.add(room, tok[2], difficulty, reward)));
    return out;
}

vector<string> do_hint(Store &store, History &hist, const vector<string> &tok) {
    vector<string> out;
    if (!ready_guard(store, out)) {
        return out;
    }
    if (!arity(tok, 2)) {
        out.push_back("ERR ARG");
        return out;
    }
    int pid = 0;
    if (!to_int(tok[1], pid) || pid < 1) {
        out.push_back("ERR ARG");
        return out;
    }
    Puzzle *puzzle = store.find(pid);
    if (puzzle == NULL) {
        out.push_back("ERR ID");
        return out;
    }
    if (puzzle->solved == 1) {
        out.push_back("ERR SOLVED");
        return out;
    }
    if (puzzle->hints >= 3) {
        out.push_back("ERR HINTS");
        return out;
    }
    if (store.gold < 5) {
        out.push_back("ERR GOLD");
        return out;
    }
    hist.push("HINT", store.snapshot());
    puzzle->hints += 1;
    store.gold -= 5;
    out.push_back("OK HINT " + to_string(pid) + " " + to_string(puzzle->hints) + " " +
                  to_string(store.gold));
    return out;
}

vector<string> do_solve(Store &store, History &hist, const vector<string> &tok) {
    vector<string> out;
    if (!ready_guard(store, out)) {
        return out;
    }
    if (!arity(tok, 2)) {
        out.push_back("ERR ARG");
        return out;
    }
    int pid = 0;
    if (!to_int(tok[1], pid) || pid < 1) {
        out.push_back("ERR ARG");
        return out;
    }
    Puzzle *puzzle = store.find(pid);
    if (puzzle == NULL) {
        out.push_back("ERR ID");
        return out;
    }
    if (puzzle->solved == 1) {
        out.push_back("ERR SOLVED");
        return out;
    }
    if (puzzle->room != store.room) {
        out.push_back("ERR ROOM");
        return out;
    }
    int cost = puzzle->difficulty / 2 + puzzle->hints * 3;
    if (store.gold < cost) {
        out.push_back("ERR GOLD");
        return out;
    }
    int gain = (puzzle->reward * 100 + puzzle->difficulty * 5) /
               (puzzle->difficulty + puzzle->hints * 2 + 1);
    hist.push("SOLVE", store.snapshot());
    puzzle->solved = 1;
    store.gold = store.gold - cost + puzzle->reward;
    store.score += gain;
    out.push_back("OK SOLVE " + to_string(pid) + " " + to_string(gain) + " " +
                  to_string(store.gold));
    return out;
}

vector<string> do_move(Store &store, History &hist, const vector<string> &tok) {
    vector<string> out;
    if (!ready_guard(store, out)) {
        return out;
    }
    if (!arity(tok, 2)) {
        out.push_back("ERR ARG");
        return out;
    }
    int target = 0;
    if (!parse_room(tok[1], store.rooms, target)) {
        out.push_back("ERR RANGE");
        return out;
    }
    if (target == store.room) {
        out.push_back("ERR SAME");
        return out;
    }
    int distance = target - store.room;
    if (distance < 0) {
        distance = -distance;
    }
    int cost = distance * 2;
    if (store.gold < cost) {
        out.push_back("ERR GOLD");
        return out;
    }
    hist.push("MOVE", store.snapshot());
    store.gold -= cost;
    store.moves += 1;
    store.room = target;
    out.push_back("OK MOVE " + to_string(target) + " " + to_string(cost) + " " +
                  to_string(store.gold));
    return out;
}
