#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int MAX_SIDE = 64;
const int MAX_PATTERN_SIDE = 8;
const int MAX_CELLS = 4096;
const int MAX_HISTORY = 200;
const long long INT_LIMIT = 1000000000LL;

struct Canvas {
    int width;
    int height;
    std::vector<int> cells;

    Canvas(int w, int h);
    int index(int x, int y) const;
    bool inside(int x, int y) const;
    int get(int x, int y) const;
    void put(int x, int y, int value);
    std::vector<int> cloneCells() const;
    bool fillFrom(const std::vector<int> &other);
};

struct Pattern {
    std::string name;
    int width;
    int height;
    std::vector<int> cells;

    int cell(int px, int py) const;
};

struct PatternLibrary {
    std::map<std::string, Pattern> patterns;

    bool add(const Pattern &pattern);
    const Pattern *find(const std::string &name) const;
    int count() const;
};

struct History {
    std::vector<std::vector<int>> stack;
    int recorded;

    History();
    void push(const std::vector<int> &cells);
    int depth() const;
    std::string undo(Canvas *canvas, long long steps);
    void clear();
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, long long &out);
bool parseUnsigned(const std::string &token, long long &out);
bool inRange(long long value, long long low, long long high);
bool validColor(long long value);
bool validRotation(long long value);
bool validDims(long long width, long long height);
bool validPatternDims(long long width, long long height);
bool parseCells(const std::string &text, int count, std::vector<int> &out);

Canvas *makeCanvas(long long width, long long height);
bool makePattern(const std::string &name, long long width, long long height,
                 const std::vector<int> &cells, Pattern &out);
bool insideLL(const Canvas *canvas, long long x, long long y);

int blend(int oldValue, int color, int opacity);
std::string applyPattern(Canvas *canvas, PatternLibrary &library, History &history,
                         const std::string &name, long long x, long long y,
                         long long scale, long long rot, long long opacity);
std::string fillRect(Canvas *canvas, History &history, long long x0, long long y0,
                     long long x1, long long y1, long long color);

void sourcePoint(int tx, int ty, int sw, int sh, int rot, int &sx, int &sy);
void patternExtent(const Pattern &pattern, int scale, int rot, int &bw, int &bh);
int sampleTransformed(const Pattern &pattern, int tx, int ty, int scale, int rot);
bool pixelValue(const Canvas *canvas, long long x, long long y, int &value);

void histogram(const Canvas &canvas, std::map<int, int> &counts);
std::vector<std::pair<int, int>> rankColors(const std::map<int, int> &counts);
std::vector<std::pair<int, int>> topColors(const std::map<int, int> &counts, int limit);
std::string rankLine(const std::map<int, int> &counts);

struct Stats {
    long long filled;
    long long empty;
    long long total;
    long long mean;
    long long colors;
};

Stats summarize(const Canvas &canvas);
std::vector<std::string> renderGrid(const Canvas &canvas);
std::vector<std::string> statsLines(const Canvas *canvas);

#endif
