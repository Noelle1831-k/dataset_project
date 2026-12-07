#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int MIN_DIM = 1;
const int MAX_DIM = 6;
const int MAX_ABS = 1000000;

struct Board {
    int rows = 0;
    int cols = 0;
    bool active = false;
    int cells[MAX_DIM][MAX_DIM] = {};

    void init(int rows_in, int cols_in);
    bool inside(int r, int c) const;
    int get(int r, int c) const;
    void put(int r, int c, int value);
    void toggle(int r, int c);
    void press(int r, int c);
    int onCount() const;
    void copyCells(std::vector<std::vector<int>> &grid) const;
};

struct Entry {
    std::string kind;
    int r = 0;
    int c = 0;
    int prev = 0;
};

struct History {
    std::vector<Entry> entries;

    void clear();
    size_t size() const;
    bool empty() const;
    void recordSet(int r, int c, int prev);
    void recordClick(int r, int c);
    bool undo(Board &board, std::string &kind);
};

struct Stats {
    long long presses = 0;
    long long sets = 0;
    long long undos = 0;
    long long solves = 0;

    void reset();
};

struct Cell {
    int r = 0;
    int c = 0;
};

bool dimsOk(int rows, int cols);

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &tok, int &out);
bool parseDims(const std::vector<std::string> &toks, int &rows, int &cols);
bool parseCell(const std::vector<std::string> &toks, int &r, int &c);
bool parseValue(const std::vector<std::string> &toks, size_t index, int &out);

std::string doInit(Board &board, History &hist, Stats &stats, int rows, int cols);
std::string doSet(Board &board, History &hist, Stats &stats, int r, int c, int value);
std::string doClick(Board &board, History &hist, Stats &stats, int r, int c);
std::string doUndo(Board &board, History &hist, Stats &stats);

std::vector<Cell> activeCells(const Board &board);
std::string countReport(const Board &board);
std::string rowString(const Board &board, int r);
std::vector<std::string> renderState(const Board &board);

void applyPress(std::vector<std::vector<int>> &grid, int rows, int cols, int r, int c);
bool chase(const std::vector<std::vector<int>> &grid, int rows, int cols,
           int mask, std::vector<Cell> &presses);
std::vector<Cell> solveBoard(const Board &board, bool &found);
std::vector<std::string> solveReport(const Board &board);

long long energy(const Board &board);
std::string evalReport(const Board &board);
std::string statsReport(const Board &board, const History &hist, const Stats &stats);
