#ifndef ASTRO_APP_HPP
#define ASTRO_APP_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

static const int MAX_ID = 999999;
static const int MAX_OBJECTS = 512;
static const int MAX_HISTORY = 64;
static const int SCALE = 1000000;
static const int RA_MAX = 359999;
static const int MAG_MIN = -30000;
static const int MAG_MAX = 30000;
static const int LAT_MIN = -90000;
static const int LAT_MAX = 90000;
static const int LON_MIN = -180000;
static const int LON_MAX = 180000;
static const int UTC_MAX = 1439;

struct Object {
    int id;
    std::string name;
    std::string kind;
    int ra;
    int dec;
    int mag;
    std::string cons;
};

struct Catalog {
    std::map<int, Object> items;
    std::vector<int> order;
};

struct HistoryEntry {
    int id;
    bool existed;
    Object before;
};

struct History {
    std::vector<HistoryEntry> entries;
};

struct Observer {
    int lat;
    int lon;
    int utc;
    bool active;
};

struct AppState {
    Catalog catalog;
    Observer observer;
    History history;
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &tok, int &out);
bool inRange(int value, int low, int high);
bool isLowerWord(const std::string &tok, int maxLen);
std::string lowerAscii(const std::string &text);
bool parseKind(const std::string &tok, std::string &out);
bool startsWith(const std::string &text, const std::string &prefix);

/* store.cpp */
void catalogInit(Catalog &cat);
int catalogCount(const Catalog &cat);
bool catalogFull(const Catalog &cat);
Object *catalogFind(Catalog &cat, int id);
bool catalogInsert(Catalog &cat, const Object &obj);
bool catalogRemove(Catalog &cat, int id);
std::vector<int> catalogIds(const Catalog &cat);
void observerInit(Observer &obs);
void observerConfigure(Observer &obs, int lat, int lon, int utc);
int observerLst(const Observer &obs);
int idiv(int num, int den);
int normalizeDeg(int value, int span);

/* history.cpp */
void historyRecord(History &hist, int id, bool existed, const Object &before);
bool historyUndo(History &hist, Catalog &cat);
void historyClear(History &hist);

/* mutations.cpp */
std::string addObject(Catalog &cat, History &hist, const Object &obj);
std::string deleteObject(Catalog &cat, History &hist, int id);
std::string updateObject(Catalog &cat, History &hist, int id,
                         const std::string &field, const std::string &text,
                         bool hasInt, int ival);
std::string configureObserver(Observer &obs, int lat, int lon, int utc);

/* query.cpp */
int sinScaled(int angleMdeg);
int cosScaled(int angleMdeg);
int hourAngle(int lstMdeg, int raMdeg);
int altitudeMdeg(const Observer &obs, const Object &obj);
bool objectMatches(const Object &obj, const std::string &needle);
std::vector<int> searchCatalog(Catalog &cat, const std::string &token);
std::vector<int> visibleCatalog(Catalog &cat, const Observer &obs,
                                int minAlt, int maxMag);

/* ranking.cpp */
std::vector<int> rankCatalog(Catalog &cat, int k);
std::vector<int> topByField(Catalog &cat, const std::string &field, int limit);
int magnitudeSpread(Catalog &cat);

/* analytics.cpp */
std::string statsLine(Catalog &cat);
int medianMagnitude(Catalog &cat, int &meanOut);

/* main.cpp */
std::string dispatchLine(const std::string &line, AppState &state);

#endif
