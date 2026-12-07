#ifndef THUMBNAIL_APP_HPP
#define THUMBNAIL_APP_HPP

#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>

const int MAX_ASSETS = 12;
const int MAX_LAYERS = 8;
const int MAX_HISTORY = 1000;
const int GRID = 32;
const int CELLS = GRID * GRID;
const long long CHECKSUM_MOD = 1000000007LL;

struct Color {
    int r;
    int g;
    int b;
};

struct Layer {
    std::string kind;
    int x;
    int y;
    int w;
    int h;
    Color color;
    std::string label;
};

struct Asset {
    std::string id;
    int width;
    int height;
    Color bg;
    std::vector<Layer> layers;
    int filters;
    std::string last_format;
    int exports;
};

struct State {
    std::vector<Asset> assets;
};

struct Pixel {
    int r;
    int g;
    int b;
};

std::vector<std::string> splitLine(const std::string &line);
bool validId(const std::string &text);
int parseUint(const std::string &text, int low, int high, bool &ok);
bool parseColor(const std::string &text, Color &color);
std::string parseKind(const std::string &text);
std::string parseFormat(const std::string &text);
std::string parseFilter(const std::string &text);
bool parseLabel(const std::string &text, std::string &label);

State newState();
int findIndex(const State &state, const std::string &assetId);
Asset *getAsset(State &state, const std::string &assetId);
const Asset *getAsset(const State &state, const std::string &assetId);
bool hasCapacity(const State &state);
Asset buildAsset(const std::string &assetId, int width, int height, const Color &color);
Layer buildLayer(const std::string &kind, int x, int y, int w, int h, const Color &color,
                 const std::string &label);
State cloneState(const State &state);
void restoreState(State &state, const State &snapshot);
void removeAssetAt(State &state, int index);

std::string cmdCreate(State &state, const std::vector<std::string> &tokens);
std::string cmdAdd(State &state, const std::vector<std::string> &tokens);
std::string cmdFilter(State &state, const std::vector<std::string> &tokens);
std::string cmdRemove(State &state, const std::vector<std::string> &tokens);

void recordState(const State &state);
int historyDepth();
std::string undoCommand(State &state, const std::vector<std::string> &tokens);

int luminance(const Color &color);
int coverageUnits(const Asset &asset);
int assetScore(const Asset &asset);
std::vector<Pixel> preview(const Asset &asset);
std::vector<int> quantized(const std::vector<Pixel> &pixels);
void exportValues(const Asset &asset, const std::string &fmt, int &size, long long &checksum);
std::string cmdExport(State &state, const std::vector<std::string> &tokens);
std::string statsReport(const State &state);

int scoreOf(const Asset &asset);
bool assetLess(const Asset *left, const Asset *right);
std::vector<const Asset *> orderAssets(const std::vector<const Asset *> &assets);
std::vector<const Asset *> topAssets(const State &state, int count,
                                     const std::string &wanted, bool hasWanted);

std::string runQuery(const State &state, const std::vector<std::string> &tokens);

#endif
