#ifndef PHOTO_FILTERIZER_APP_HPP
#define PHOTO_FILTERIZER_APP_HPP

#include <cstddef>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

const int MAX_IMAGES = 64;
const int MAX_DIM = 64;
const int CHANNELS = 3;
const int MAX_HISTORY = 64;
const int INTENSITY_MIN = 0;
const int INTENSITY_MAX = 100;
const int BUCKETS = 8;
const int BUCKET_WIDTH = 32;
const int CHECKSUM_MOD = 1000009;

struct Image {
    std::string ident;
    int width;
    int height;
    int count;
    std::vector<int> pixels;
    std::string lastFilter;
    int applied;
};

struct Snapshot {
    std::vector<int> pixels;
    std::string lastFilter;
    int applied;
};

struct Store {
    std::map<std::string, Image> items;
    std::map<std::string, std::vector<Snapshot> > history;
};

struct Scored {
    int tone;
    std::string ident;
};

std::vector<std::string> tokenize(const std::string &line);
bool isIntToken(const std::string &tok);
bool parseInteger(const std::string &tok, long long &value);
bool parseRange(const std::string &tok, long long low, long long high, long long &value);
bool validId(const std::string &tok);
std::string parseFilter(const std::string &tok);
bool arity(const std::vector<std::string> &tokens, std::size_t count);

Image buildImage(const std::string &ident, int width, int height, int seed);
Snapshot takeSnapshot(const Image &image);
void restoreSnapshot(Image &image, const Snapshot &snap);
bool storeHas(const Store &store, const std::string &ident);
bool storeFull(const Store &store);
Image *getImage(Store &store, const std::string &ident);
bool addImage(Store &store, const std::string &ident, int width, int height, int seed);
std::vector<std::string> storeIds(const Store &store);
std::vector<Snapshot> *storeStack(Store &store, const std::string &ident);

bool pushSnapshot(Store &store, Image &image);
bool undoSnapshot(Store &store, Image &image, int &remaining);

int clamp8(int value);
int blendChannel(int channel, int target, int intensity);
bool targetFor(const std::string &name, int red, int green, int blue, int *out);
std::string applyFilter(Store &store, Image &image, const std::string &name, int intensity);

std::vector<std::string> selectedIds(const Store &store, const std::string &filterName, bool useFilter);
int histogramCount(const Image &image, int bucket);

std::vector<Scored> rankEntries(const Store &store, const std::vector<std::string> &ids);
std::string rankLine(const Store &store, const std::vector<std::string> &ids, int limit);
std::string listLine(const std::vector<std::string> &ids);

int luma(int red, int green, int blue);
void channelMeans(const Image &image, int &meanRed, int &meanGreen, int &meanBlue);
int meanLuma(const Image &image);
void lumExtremes(const Image &image, int &low, int &high);
int checksum(const Image &image);
std::string previewLine(const Image &image);

#endif
