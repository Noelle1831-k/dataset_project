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

const int MAX_ITEMS = 256;
const int HIST_MAX = 32;
const std::size_t ID_LIMIT = 16;
const std::size_t NAME_LIMIT = 60;
const long long SIZE_LIMIT = 10485760;
const long long DUR_LIMIT = 86400000;
const long long DATE_FLOOR = 19700101;
const long long DATE_CEIL = 21001231;

struct Media {
    std::string id;
    std::string name;
    std::string kind;
    long long dur = 0;
    long long size = 0;
    long long date = 0;
};

struct Reject {
    std::string code;
};

struct Store {
    std::vector<Media> items;
    int limit = MAX_ITEMS;
};

struct History {
    std::vector<std::vector<Media>> frames;
    int limit = HIST_MAX;
};

struct RenamePlan {
    std::vector<std::pair<std::string, std::string>> steps;
    long long start = 0;
    long long step = 0;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &token, long long &out);
long long readInt(const std::string &token, long long low, long long high);
bool validWord(const std::string &text, std::size_t limit);
bool validId(const std::string &text);
bool validName(const std::string &text);
bool validKind(const std::string &text);
bool validField(const std::string &text);
std::string decodeOptional(const std::string &text);
void requireArity(const std::vector<std::string> &args, std::size_t want);

Media *findMedia(Store &store, const std::string &id);
std::string nameOwner(Store &store, const std::string &name, const std::string &skipId);
void insertMedia(Store &store, const Media &rec);
bool removeMedia(Store &store, const std::string &id);
std::vector<Media> snapshotStore(Store &store);
void restoreStore(Store &store, const std::vector<Media> &snap);
std::vector<Media> sortedItems(Store &store);
std::vector<Media> byKind(Store &store, const std::string &kind);
int kindCount(Store &store, const std::string &kind);

int recordSnapshot(History &hist, const std::vector<Media> &snap);
int undoFrames(History &hist, Store &store, int count);

Media buildRecord(const std::vector<std::string> &args);
std::string addMedia(Store &store, const std::vector<std::string> &args);
void applyField(Media &rec, const std::string &field, const std::string &token);
std::string updateMedia(Store &store, const std::vector<std::string> &args);
std::string deleteMedia(Store &store, const std::vector<std::string> &args);
std::pair<std::string, std::string> splitName(const std::string &name);
RenamePlan planRename(Store &store, const std::vector<std::string> &args);
std::string applyRename(Store &store, const std::vector<std::string> &args);

std::vector<std::string> listFiles(Store &store, const std::vector<std::string> &args);

std::vector<std::string> rankList(Store &store, const std::vector<std::string> &args);

std::string statsLine(Store &store);

#endif
