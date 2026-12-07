#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty, Dup, Occupied, Range, Syntax, Solved };

struct Piece {
    std::string id;
    std::string cat;
    int targetSlot = 0;
    int targetRot = 0;
    int slot = 0;
    int rot = 0;
    int hints = 0;
    int moves = 0;
    int turns = 0;
};

struct Args {
    std::unordered_map<std::string, std::string> fields;
    bool has(const std::string &key) const;
};

struct Parsed {
    bool ok = false;
    std::string cmd;
    Args args;
    std::string err;
};

struct Registry {
    std::unordered_map<std::string, Piece> pieces;
    std::unordered_map<int, std::string> bySlot;
    Piece *find(const std::string &id);
    const Piece *find(const std::string &id) const;
    Piece *occupant(int slot);
    void add(const Piece &piece);
    void place(Piece &piece, int slot, int rot);
    std::vector<Piece> snapshot() const;
    void restore(const std::vector<Piece> &saved);
    int size() const;
};

struct Journal {
    std::vector<std::vector<Piece>> snapshots;
    void record(const Registry &registry);
    int depth() const;
    bool canRollback(int count) const;
    int rollback(Registry &registry, int count);
};

struct Row {
    std::string cat;
    int pieces = 0;
    int solved = 0;
    int score = 0;
};

struct OpsResult {
    bool handled = false;
    std::vector<std::string> lines;
};

bool validName(const std::string &raw);
int parseInt(const std::string &raw, int low, int high, bool &ok);
bool hasExactKeys(const Args &args, std::initializer_list<std::string_view> allowed);
Parsed lexLine(const std::string &line);

Piece makePiece(const std::string &id, const std::string &cat, int targetSlot, int targetRot);
int pieceFit(const Piece &piece);
int pieceScore(const Piece &piece);
std::string pieceState(const Piece &piece);

OpsResult handleMutation(Registry &registry, Journal &journal, const std::string &cmd, const Args &args);

std::string pieceLine(const Piece &piece);
std::string rankLine(int index, const Row &row);
std::vector<std::string> summaryLines(const Registry &registry);

bool stateNameAllowed(const std::string &value);
bool stateMatches(const Piece &piece, const std::string &wanted);
std::vector<const Piece *> filterPieces(const Registry &registry, const std::string &cat, const std::string &state);
std::vector<Row> leaderboardRows(const Registry &registry, int limit);
}
