#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Tile {
    int id;
    int x;
    int y;
    int w;
    int h;
    int rot;
    int border;
};

struct Rect {
    long long left;
    long long top;
    long long right;
    long long bottom;
};

struct Store {
    bool active = false;
    int width = 0;
    int height = 0;
    int background = 0;
    std::vector<Tile> tiles;

    bool hasCanvas() const;
    void resetState(int newWidth, int newHeight, int newBackground);
    int count() const;
    Tile *find(int tileId);
    const Tile *find(int tileId) const;
    std::vector<Tile> allTiles() const;
    bool insert(const Tile &tile);
    bool replace(const Tile &tile);
    bool erase(int tileId);
};

struct HistoryRecord {
    std::string kind;
    int id = 0;
    bool hasTile = false;
    Tile tile = {0, 0, 0, 0, 0, 0, 0};
};

struct History {
    std::vector<HistoryRecord> records;

    void clear();
    void recordPlaceNew(int tileId);
    void recordPlaceUpdate(int tileId, const Tile &previous);
    void recordRemove(int tileId, const Tile &previous);
    std::string undo(Store &store);
};

bool parseInteger(const std::string &token, long long &value);
std::vector<std::string> tokenize(const std::string &line);
bool readValues(const std::vector<std::string> &tokens, int first,
                int count, std::vector<long long> &values);

void effectiveSize(const Tile &tile, long long &outerWidth,
                   long long &outerHeight);
long long tileArea(const Tile &tile);
Rect footprint(const Tile &tile);
Tile copyTile(const Tile &tile);

std::string reset(Store &store, History &history,
                  const std::vector<std::string> &tokens);
std::string place(Store &store, History &history,
                  const std::vector<std::string> &tokens);
std::string remove(Store &store, History &history,
                   const std::vector<std::string> &tokens);
std::string show(Store &store, const std::vector<std::string> &tokens);
std::string top(Store &store, const std::vector<std::string> &tokens);
std::string stats(Store &store);
std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens);
