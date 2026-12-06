
#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace gfx {

const long long MAX_DIM = 4096;
const long long MAX_ADJUST = 100;
const std::size_t MAX_ID = 16;
const std::size_t MAX_TOKEN = 12;
const std::size_t MAX_HISTORY = 32;

struct Layer {
    std::string id;
    std::string parent;
    std::string tag;
    std::string shape;
    long long w;
    long long h;
    long long bright;
    long long contrast;
    long long pixels;
    long long rev;
    long long font;
    long long angle;
};

struct Store {
    std::map<std::string, Layer> layers;
    std::vector<std::string> order;

    Store();
    void reset();
    std::size_t count() const;
    Layer *get(const std::string &ident);
    const Layer *get(const std::string &ident) const;
    bool has(const std::string &ident) const;
    bool add(const Layer &layer);
    bool remove(const std::string &ident);
    std::vector<Layer> all() const;
    std::vector<Layer> sortedAll() const;
    std::vector<Layer> capture() const;
    void restore(const std::vector<Layer> &frame);
};

struct History {
    Store *store;
    std::vector<std::vector<Layer>> frames;

    explicit History(Store *target);
    void push();
    bool drop();
    bool canUndo() const;
    bool undo();
    void clear();
    std::size_t depth() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool isValidId(const std::string &tok);
bool isValidToken(const std::string &tok);
bool parseIntStrict(const std::string &tok, long long &out);
bool parseRanged(const std::string &tok, long long lo, long long hi, long long &out);
bool splitRow(const std::vector<std::string> &parts, std::size_t count, std::vector<std::string> &args);

long long scalePixels(long long pixels, long long newArea, long long oldArea);
Layer buildLayerRecord(const std::string &ident, long long w, long long h);
std::string makeLayer(Store &store, const std::string &ident, const std::string &wTok, const std::string &hTok);
std::string cropLayer(Store &store, const std::string &ident, const std::string &xTok, const std::string &yTok, const std::string &cwTok, const std::string &chTok);
std::string resizeLayer(Store &store, const std::string &ident, const std::string &nwTok, const std::string &nhTok);
std::string rotateLayer(Store &store, const std::string &ident, const std::string &degTok);
std::string adjustLayer(Store &store, const std::string &ident, const std::string &field, const std::string &deltaTok);
std::string annotateLayer(Store &store, const std::string &ident, const std::string &tag, const std::string &fontTok, const std::string &shape);
std::string applyFilter(Store &store, const std::string &ident, const std::string &kind);

bool prefixMatch(const std::string &value, const std::string &prefix);
std::vector<Layer> selectLayers(const Store &store, const std::string &tag, const std::string &prefix);
std::vector<Layer> selectByArea(const Store &store, long long minArea, long long maxArea);
std::vector<Layer> selectFlagged(const Store &store, long long minRev, long long &scanned);
std::string rowFields(const Layer &layer);
std::string fullFields(const Layer &layer);
long long findDuplicates(const Store &store);

long long scoreOf(const Layer &layer);
bool rankLess(const Layer &a, const Layer &b);
std::vector<Layer> topK(const Store &store, long long k);
std::string rankRow(const Layer &layer);

struct Stats {
    long long n;
    long long totalW;
    long long totalH;
    long long meanPixels;
    long long medianPixels;
    long long maxPixels;
    long long minPixels;
    long long meanBright;
    long long meanContrast;
};

long long signedFloorMean(const std::vector<long long> &values);
long long signedFloorPair(long long a, long long b);
long long medianOf(std::vector<long long> values);
Stats summarize(const Store &store);
std::string statsRow(const Store &store);
std::vector<long long> bandCounts(const Store &store);
std::string spreadReport(const Store &store);

}

#endif
