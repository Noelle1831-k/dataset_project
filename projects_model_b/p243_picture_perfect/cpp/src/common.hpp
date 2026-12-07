#pragma once

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0, Syntax, UnknownCmd, MissingArg, BadArg, DuplicateId,
    SlotTaken, UnknownId, AlreadyPlaced, NotPlaced, NoHistory, ArgRange
};

struct Command {
    std::string name;
    std::vector<std::pair<std::string, std::string>> args;

    bool has(const std::string &key) const;
    std::string value(const std::string &key) const;
};

struct Piece {
    i64 id = 0;
    i64 row = 0;
    i64 col = 0;
    int edges[4] = {0, 0, 0, 0};
    i64 rot = 0;
    bool placed = false;
    i64 fit = 0;

    i64 edgeOn(int side) const;
    std::string state() const;
};

struct Counters {
    i64 pieces = 0;
    i64 placed = 0;
    i64 idle = 0;
};

struct Registry {
    std::map<i64, Piece> byId;
    std::map<i64, i64> slotToId;
    i64 placedCount = 0;

    Status add(const Piece &piece);
    Piece *get(i64 id);
    const Piece *get(i64 id) const;
    Piece *at(i64 row, i64 col);
    const Piece *at(i64 row, i64 col) const;
    std::vector<Piece *> pieces();
    std::vector<const Piece *> pieces() const;
    void mark(Piece &piece, bool flag);
    void recount();
    Counters counters() const;
};

struct JournalEntry {
    i64 id = 0;
    i64 rot = 0;
    bool placed = false;
    i64 fit = 0;
};

class Journal {
public:
    void record(i64 id, const Piece &before);
    i64 size() const;
    i64 undo(Registry &repo, i64 count);
    void clear();
private:
    std::deque<JournalEntry> entries_;
};

struct OperationResult {
    Status status = Status::Ok;
    std::string kind;
    i64 id = 0;
    i64 row = 0;
    i64 col = 0;
    i64 rot = 0;
    i64 fit = 0;
    i64 grade = 0;
    i64 applied = 0;
    i64 remaining = 0;
};

class Operations {
public:
    Operations(Registry &repo, Journal &journal);
    OperationResult registerPiece(const Command &cmd);
    OperationResult place(const Command &cmd);
    OperationResult rotate(const Command &cmd);
    OperationResult remove(const Command &cmd);
    OperationResult rollback(const Command &cmd);
private:
    Registry &repo_;
    Journal &journal_;
};

struct FilterSpec {
    bool hasRow = false;
    bool hasCol = false;
    bool hasMinfit = false;
    i64 row = 0;
    i64 col = 0;
    i64 minfit = 0;
    std::string state = "any";
    std::string sort = "fit";
    std::string order = "desc";
    i64 limit = 0;
};

struct Aggregate {
    i64 pieces = 0;
    i64 placed = 0;
    i64 idle = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 best = 0;
    i64 bestId = 0;
    i64 perfect = 0;
};

std::string trim(const std::string &text);
bool tokenize(const std::string &line, Command &out);
bool parseI64(const std::string &text, i64 lo, i64 hi, i64 &out);
Status argInt(const Command &cmd, const std::string &key, i64 lo, i64 hi, i64 &out);
Status argIntDefault(const Command &cmd, const std::string &key, i64 lo, i64 hi, i64 fallback, i64 &out);
Status argChoice(const Command &cmd, const std::string &key, const std::vector<std::string> &allowed, std::string &out);
Status argChoiceDefault(const Command &cmd, const std::string &key, const std::vector<std::string> &allowed, const std::string &fallback, std::string &out);
Status argEdges(const Command &cmd, const std::string &key, Piece &piece);
bool strayKey(const Command &cmd, const std::vector<std::string> &allowed);
std::string errorToken(Status status);

Piece buildPiece(i64 id, i64 row, i64 col, const Piece &edges);
bool neighbourSlot(i64 row, i64 col, int side, i64 &nextRow, i64 &nextCol);
int oppositeSide(int side);
i64 evaluateFit(const Piece &piece, const Registry &repo);
i64 gradeOf(i64 fit);
JournalEntry snapshotOf(const Piece &piece);
void restorePiece(Piece &piece, const JournalEntry &before);

Status parseFilterSpec(const Command &cmd, FilterSpec &spec);
std::vector<Piece *> filterPieces(Registry &repo, const FilterSpec &spec);

Aggregate aggregatePieces(const std::vector<Piece *> &pieces, const Counters &counts);
std::string renderRegister(const OperationResult &result);
std::string renderStatus(const OperationResult &result);
std::string renderRemove(const OperationResult &result);
std::string renderRollback(const OperationResult &result);
std::vector<std::string> renderFilter(const std::vector<Piece *> &pieces);
std::string renderReport(const Aggregate &agg);
std::string renderError(Status status);
} // namespace engine
