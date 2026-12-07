#include "app.hpp"

Store::Store() {
    rooms = 0;
    gold = 0;
    score = 0;
    moves = 0;
    room = 1;
    seq = 0;
    ready = false;
}

void Store::reset(int roomsValue, int goldValue) {
    rooms = roomsValue;
    gold = goldValue;
    score = 0;
    moves = 0;
    room = 1;
    seq = 0;
    ready = true;
    puzzles.clear();
    index.clear();
}

int Store::add(int roomValue, const string &kind, int difficulty, int rewardValue) {
    seq += 1;
    Puzzle puzzle;
    puzzle.pid = seq;
    puzzle.room = roomValue;
    puzzle.kind = kind;
    puzzle.difficulty = difficulty;
    puzzle.reward = rewardValue;
    puzzle.hints = 0;
    puzzle.solved = 0;
    puzzles.push_back(puzzle);
    index[seq] = static_cast<int>(puzzles.size()) - 1;
    return seq;
}

Puzzle *Store::find(int pid) {
    map<int, int>::iterator it = index.find(pid);
    if (it == index.end()) {
        return NULL;
    }
    return &puzzles[static_cast<size_t>(it->second)];
}

vector<Puzzle> Store::unsolved() {
    vector<Puzzle> out;
    for (size_t i = 0; i < puzzles.size(); i += 1) {
        if (puzzles[i].solved == 0) {
            out.push_back(puzzles[i]);
        }
    }
    return out;
}

Snapshot Store::snapshot() {
    Snapshot snap;
    snap.rooms = rooms;
    snap.gold = gold;
    snap.score = score;
    snap.moves = moves;
    snap.room = room;
    snap.seq = seq;
    snap.ready = ready;
    snap.rows = puzzles;
    return snap;
}

void Store::restore(const Snapshot &snap) {
    rooms = snap.rooms;
    gold = snap.gold;
    score = snap.score;
    moves = snap.moves;
    room = snap.room;
    seq = snap.seq;
    ready = snap.ready;
    puzzles = snap.rows;
    index.clear();
    for (size_t i = 0; i < puzzles.size(); i += 1) {
        index[puzzles[i].pid] = static_cast<int>(i);
    }
}
