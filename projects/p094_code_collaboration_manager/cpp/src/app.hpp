#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

static const int MAX_DEVS = 64;
static const int MAX_FILES = 64;
static const int MAX_PATCHES = 32;
static const int MAX_HISTORY = 256;
static const int KIND_DEV = 1;
static const int KIND_FILE = 2;
static const int KIND_COMMIT = 3;

struct Dev {
    std::string did;
    std::string name;
    int skill;
    int commits;
    long long changed;
};

struct Patch {
    int start;
    int end;
    int newlines;
    int seq;
};

struct Cluster {
    int start;
    int end;
    int newlines;
};

struct CodeFile {
    std::string fid;
    std::string path;
    std::string owner;
    int lines;
    int version;
    bool locked;
    std::string lock;
    std::vector<Patch> patches;
};

struct HistRec {
    int kind;
    std::string key;
    std::string dev;
    int prevLines;
    int prevVersion;
    long long changed;
};

struct Store {
    std::map<std::string, Dev> devs;
    std::map<std::string, CodeFile> files;
    int totalCommits;
    std::vector<HistRec> history;

    Store();
    Dev *dev(const std::string &did);
    CodeFile *code(const std::string &fid);
    bool nameTaken(const std::string &name) const;
    bool pathTaken(const std::string &path) const;
    int lockLoad(const std::string &did) const;
    long long totalLines() const;
    long long totalChanged() const;
};

std::vector<std::string> tokenize(const std::string &line);
bool isIntToken(const std::string &tok);
bool parseInteger(const std::string &tok, long long &out);
bool inRange(const std::string &tok, long long low, long long high, long long &out);
bool validText(const std::string &tok, std::size_t limit, const char *allowed);
bool validId(const std::string &tok);
bool validPath(const std::string &tok);
bool expectCount(const std::vector<std::string> &tokens, std::size_t count);

std::vector<Cluster> mergePatches(const std::vector<Patch> &patches);
std::string handleDev(Store &store, const std::vector<std::string> &tokens);
std::string handleFile(Store &store, const std::vector<std::string> &tokens);
std::string handleOpen(Store &store, const std::vector<std::string> &tokens);
std::string handleEdit(Store &store, const std::vector<std::string> &tokens);
std::string handleCommit(Store &store, const std::vector<std::string> &tokens);

void record(Store &store, int kind, const std::string &key, const std::string &dev, int prevLines, int prevVersion, long long changed);
std::string undo(Store &store, const std::vector<std::string> &tokens);

std::string handleQuery(Store &store, const std::vector<std::string> &tokens);
std::string handleFind(Store &store, const std::vector<std::string> &tokens);
std::string handleReview(Store &store, const std::vector<std::string> &tokens);
std::string handleTop(Store &store, const std::vector<std::string> &tokens);
long long medianValue(std::vector<int> values);
std::string busiestDev(const Store &store);
std::string handleStats(Store &store, const std::vector<std::string> &tokens);

#endif
