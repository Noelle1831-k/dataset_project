#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <vector>

namespace tg {

const int MODULUS = 1000003;
const int MAX_DIM = 64;
const int BUCKETS = 8;

struct Layer {
    std::string id;
    int w;
    int h;
    int seed;
    std::vector<int> pixels;
    Layer();
    Layer(const std::string &lid, int width, int height, int sd);
    Layer clone() const;
    int get(int x, int y) const;
    void put(int x, int y, int value);
};

struct Store {
    std::map<std::string, Layer> layers;
    std::vector<std::string> order;
    bool has(const std::string &id) const;
    Layer *get(const std::string &id);
    void add(const Layer &layer);
    void remove(const std::string &id);
    int count() const;
    std::vector<std::string> ids() const;
};

struct Snapshot {
    std::string id;
    bool created;
    Layer prev;
};

struct History {
    std::vector<Snapshot> entries;
    void record(const std::string &id, const Layer *previous);
    int depth() const;
    bool canUndo(int count) const;
    int undo(Store &store, int count);
};

struct Totals {
    int low;
    int high;
    long long total;
};

struct Stats {
    int low;
    int high;
    long long total;
    int mean;
    int median;
    int distinct;
    int sum;
};

struct RankRow {
    long long total;
    int high;
    int low;
    int distinct;
    std::string id;
};

struct Histogram {
    int counts[BUCKETS];
};

std::vector<std::string> tokenize(const std::string &line);
bool parseUint(const std::string &text, long long &out);
bool validId(const std::string &text);
bool inRange(long long value, long long low, long long high);
int clampInt(int value, int low, int high);

std::string err(const std::string &code);
std::string okLine(const std::string &head, const std::vector<std::string> &parts);
std::vector<long long> globalStats(const Store &store);
std::string globalLine(const Store &store);

int checksum(const Layer &layer);
Totals totals(const Layer &layer);
int distinctCount(const Layer &layer);

int noiseDelta(int seed, int x, int y, int scale, int intensity);
int blendValue(const std::string &mode, int base, int other, int alpha);
std::string doLayer(Store &store, History &history, const std::vector<std::string> &args);
std::string doSet(Store &store, History &history, const std::vector<std::string> &args);
std::string doFill(Store &store, History &history, const std::vector<std::string> &args);
std::string doNoise(Store &store, History &history, const std::vector<std::string> &args);
std::string doBlend(Store &store, History &history, const std::vector<std::string> &args);
std::string doTile(Store &store, History &history, const std::vector<std::string> &args);

Stats layerStats(const Layer &layer);
Histogram layerHistogram(const Layer &layer);
std::string statsLine(const Layer &layer);
std::string histLine(const Layer &layer);

std::vector<RankRow> rankingRows(const Store &store);
bool rankBefore(const RankRow &left, const RankRow &right);
std::string rankLine(const Store &store, int limit);

std::string doUndo(Store &store, History &history, const std::vector<std::string> &args);
std::string dispatch(Store &store, History &history, const std::vector<std::string> &tokens);
int run();

}

#endif
