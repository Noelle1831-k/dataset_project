#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_SIDE = 8;
const int MAX_CELLS = 36;
const int LCG_MOD = 2147483647;
const int LCG_MULT = 48271;
const int INT_LIMIT = 2000000000;

struct Action {
    std::string kind;
    int first;
    int second;
    int degrees;
    Action(const std::string &kindValue, int firstValue, int secondValue, int degreeValue);
};

struct Hint {
    std::string kind;
    int first;
    int second;
    int gain;
    Hint(const std::string &kindValue, int firstValue, int secondValue, int gainValue);
};

struct Puzzle {
    std::string id;
    std::string category;
    int rows;
    int cols;
    int n;
    std::vector<int> slots;
    std::vector<int> rotations;
    std::vector<Action> history;
    Puzzle(const std::string &idValue, const std::string &categoryValue,
           int rowValue, int colValue, int seedValue);
    bool isIdentity() const;
};

struct Store {
    std::map<std::string, Puzzle> puzzles;
    bool exists(const std::string &puzzleId) const;
    bool add(const Puzzle &puzzle);
    Puzzle *get(const std::string &puzzleId);
    std::vector<Puzzle *> all();
    std::vector<std::string> categories();
    int count() const;
};

namespace parser {
std::string trim(const std::string &line);
std::vector<std::string> tokenize(const std::string &line);
bool toInt(const std::string &token, int &value);
bool inRange(int value, int low, int high);
bool isIdCharacter(char ch);
bool validId(const std::string &token);
bool validCategory(const std::string &token);
}

namespace analytics {
int piecePoints(Puzzle *puzzle, int piece, int slot);
int slotPoints(Puzzle *puzzle, int slot);
int puzzlePoints(Puzzle *puzzle);
int completionPct(Puzzle *puzzle);
int countFixed(Puzzle *puzzle);
int meanPct(const std::vector<Puzzle *> &puzzles);
int medianPct(const std::vector<Puzzle *> &puzzles);
std::string statsLine(Store &store);
}

namespace history {
void record(Puzzle *puzzle, const std::string &kind, int first, int second, int degrees);
int normalize(int angle);
bool undoOne(Puzzle *puzzle);
int undo(Puzzle *puzzle, int steps);
}

namespace mutations {
bool swapSlots(Puzzle *puzzle, int first, int second);
bool rotatePiece(Puzzle *puzzle, int slot, int degrees);
Hint findHint(Puzzle *puzzle);
int solvePuzzle(Puzzle *puzzle);
}

namespace ranking {
std::vector<Puzzle *> rankPuzzles(const std::vector<Puzzle *> &puzzles);
std::vector<Puzzle *> topK(const std::vector<Puzzle *> &puzzles, int limit);
int rankPosition(const std::vector<Puzzle *> &puzzles, const std::string &puzzleId);
}

namespace query {
std::vector<Puzzle *> selectCategory(Store &store, const std::string &category);
std::vector<std::string> listLines(Store &store, const std::string &category, int limit);
std::vector<Puzzle *> findPuzzlesByPrefix(Store &store, const std::string &prefix);
}

#endif
