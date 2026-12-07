#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_ID = 100000;
const int MAX_SCORE = 1000;
const int MAX_FRAMES = 100000;
const int MAX_RECORDS = 128;
const int MAX_BUDGET = 1000;
const int HISTORY_CAP = 64;
const int OUTLIER_DELTA = 200;
const int SPORT_COUNT = 4;

struct ParseResult {
    std::string code;
    int value;
};

struct Record {
    int id;
    std::string athlete;
    std::string sport;
    int score;
    int frames;
};

class Store {
public:
    std::map<int, Record> records;
    int capacity;

    Store();
    void reset();
    int size() const;
    bool contains(int id) const;
    Record *get(int id);
    bool insert(const Record &rec);
    bool remove(int id);
    std::vector<Record> allRecords() const;
    std::vector<Record> bySport(const std::string &sport) const;
};

struct UndoOp {
    int kind;
    int id;
    std::string athlete;
    std::string sport;
    int score;
    int frames;
};

class History {
public:
    std::vector<UndoOp> ops;

    History();
    void reset();
    int size() const;
    void pushDelete(int id);
    void pushUpdate(int id, int score, int frames);
    void pushAdd(const Record &rec);
    void push(const UndoOp &op);
    std::string undo(Store &store);
};

struct Stats {
    int count;
    int sumFrames;
    int mean;
    int median;
    int low;
    int high;
    int outliers;
};

struct DrillPlan {
    int value;
    std::vector<int> chosen;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseIntegerRaw(const std::string &tok, int &out);
ParseResult parseId(const std::string &tok);
ParseResult parseScore(const std::string &tok);
ParseResult parseFrames(const std::string &tok);
ParseResult parseSport(const std::string &tok);
ParseResult parseBudget(const std::string &tok);
std::string sportAt(int index);
bool validAthlete(const std::string &tok);

std::string addRecord(Store &store, History &history, int id, const std::string &athlete,
                      const std::string &sport, int score, int frames);
std::string updateRecord(Store &store, History &history, int id, int score, int frames);
std::string deleteRecord(Store &store, History &history, int id);

bool compareDesc(const Record &left, const Record &right);
std::vector<Record> scanRange(const Store &store, const std::string &sport, int lo, int hi);
std::vector<std::string> formatListing(const std::vector<Record> &hits);
std::vector<int> collectScores(const std::vector<Record> &records);

std::vector<Record> ranked(const std::vector<Record> &records);
std::vector<Record> topK(const Store &store, int k, const std::string &sport, bool filterSport);
std::vector<std::string> formatRanking(const std::vector<Record> &rows);

Stats summarize(const std::vector<Record> &records);
std::string formatStats(const Stats &stats);
DrillPlan planDrill(const std::vector<Record> &records, int budget);
std::string formatDrill(const DrillPlan &plan);

#endif
