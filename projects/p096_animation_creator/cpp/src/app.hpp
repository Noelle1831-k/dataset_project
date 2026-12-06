#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>

const int MAX_TRACKS = 256;
const int MAX_KEYS = 128;
const int MAX_HISTORY = 200;

struct Keyframe {
    long long frame;
    long long x;
    long long y;
    int ease;
};

struct Track {
    int id;
    std::string name;
    std::string kind;
    std::vector<Keyframe> frames;
};

struct Store {
    std::vector<Track> tracks;
};

struct UndoAction {
    int op;
    int id;
    long long frame;
    Track snapshot;
};

struct History {
    std::vector<UndoAction> actions;
};

std::vector<std::string> tokenizeLine(const std::string &line);
bool isDigitToken(const std::string &tok);
bool parseRange(const std::string &tok, long long lo, long long hi, long long &out);
bool parseId(const std::string &tok, int &out);
bool parseFrame(const std::string &tok, long long &out);
bool parseCoord(const std::string &tok, long long &out);
bool validName(const std::string &tok);
int kindCode(const std::string &tok);
int easeCode(const std::string &tok);
long long truncDiv(long long num, long long den);

Track *storeFind(Store &store, int id);
int storeFindIndex(const Store &store, int id);
bool storeAdd(Store &store, const Track &track);
bool storeRemoveAt(Store &store, int index, Track &out);
int keyFind(const Track &track, long long frame);
bool keyInsert(Track &track, long long frame, long long x, long long y, int ease);
bool keyRemove(Track &track, long long frame);

void historyRecord(History &history, const UndoAction &action);
std::string historyUndo(Store &store, History &history);

std::string cmdDef(Store &store, History &history, const std::vector<std::string> &args);
std::string cmdKey(Store &store, History &history, const std::vector<std::string> &args);
std::string cmdDel(Store &store, History &history, const std::vector<std::string> &args);

bool sampleSegment(const Keyframe &first, const Keyframe &second, long long frame,
                   long long &outX, long long &outY);
bool interpolate(const Track &track, long long frame, long long &outX, long long &outY);
std::string cmdQuery(Store &store, const std::vector<std::string> &args);
std::string cmdList(Store &store, const std::vector<std::string> &args);

long long trackMotion(const Track &track);
long long medianValue(const std::vector<long long> &values);
std::string cmdStats(Store &store, const std::vector<std::string> &args);
std::string cmdRank(Store &store, const std::vector<std::string> &args);

#endif
