#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

const int UNSET = -1;
const int MAX_DIM = 256;
const int MAX_PIXELS = 65536;
const int MAX_HISTORY = 128;
const int BIN_COUNT = 4096;

struct Image {
    std::string ident;
    int width;
    int height;
    std::vector<int> cells;
};

struct HistoryEntry {
    std::string kind;
    std::string ident;
    std::vector<int> indices;
    std::vector<int> oldValues;
};

struct Store {
    std::vector<Image *> images;
    std::vector<HistoryEntry> history;
};

struct BinAccum {
    int count;
    long long sumRed;
    long long sumGreen;
    long long sumBlue;
};

struct BinRow {
    int count;
    int key;
    int red;
    int green;
    int blue;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
std::string toUpperText(const std::string &text);
bool parseIntStrict(const std::string &tok, long long &out);
bool parseScalar(const std::string &tok, long long lo, long long hi, long long &out);
bool parseId(const std::string &tok, std::string &out);
bool parseHexColor(const std::string &tok, int &out);
std::string hexText(int packed);
int channelOf(int packed, int shift);
int packColor(int red, int green, int blue);

/* store.cpp */
Image *findImage(Store &state, const std::string &ident);
bool hasImage(Store &state, const std::string &ident);
Image *createImage(Store &state, const std::string &ident, int width, int height);
void dropImage(Store &state, const std::string &ident);
int cellIndex(const Image &image, int x, int y);
bool inBounds(const Image &image, int x, int y);
int filledCount(const Image &image);
std::vector<int> rectCells(const Image &image, int x0, int y0, int x1, int y1);
bool validRect(const Image &image, int x0, int y0, int x1, int y1);

/* history.cpp */
void recordEntry(Store &state, const std::string &kind, const std::string &ident,
                 const std::vector<int> &indices, const std::vector<int> &oldValues);
int historyDepth(Store &state);
std::string peekKind(Store &state);
bool applyUndo(Store &state, std::string &kind, std::string &ident, int &restored);

/* query.cpp */
int redOf(int packed);
int greenOf(int packed);
int blueOf(int packed);
int binId(int packed);
int occupiedBins(const std::vector<int> &colors);
int luminance(int packed);
std::vector<int> iterColors(const Image &image);
int distinctCount(const std::vector<int> &colors);
std::vector<long long> channelTotals(const std::vector<int> &colors);
std::pair<int, int> luminanceRange(const std::vector<int> &colors);
std::vector<int> rectScan(const Image &image, int x0, int y0, int x1, int y1);
bool colorInRange(int packed, const int *bounds);

/* mutations.cpp */
std::vector<std::string> cmdImg(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdSet(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdShade(Store &state, const std::vector<std::string> &args);
std::vector<std::string> cmdUndo(Store &state, const std::vector<std::string> &args);

/* ranking.cpp */
void buildBins(const std::vector<int> &colors, std::vector<BinAccum> &bins);
std::vector<BinRow> rankRows(const std::vector<int> &colors, int limit);
std::vector<std::string> cmdPalette(Store &state, const std::vector<std::string> &args,
                                    bool invert);

/* analytics.cpp */
int complementColor(int packed);
std::vector<std::string> renderPalette(const std::string &verb, const std::string &ident,
                                       const std::vector<BinRow> &rows, bool invert);
std::string statsLine(const Image &image, const std::vector<int> &colors);
std::vector<std::string> cmdStats(Store &state, const std::vector<std::string> &args);

#endif
