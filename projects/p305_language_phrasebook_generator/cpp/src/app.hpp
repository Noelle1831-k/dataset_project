#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>
#include <utility>

extern const char *const CATEGORIES[6];
extern const char *const GOALS[4];
extern const char *const FIELDS[4];

const int MAX_TEXT = 32;
const int MAX_IDENT = 24;
const int MAX_PHRASES = 4096;
const int JOURNAL_LIMIT = 64;
const int MASTERED_AT = 80;
const int MASTERY_MAX = 100;
const int MASTERY_MIN = 0;
const int QUIZ_LIMIT = 50;

typedef std::vector<std::string> Lines;

struct Record {
    std::string id;
    std::string cat;
    int level = 0;
    std::string text;
    int mastery = 0;
};

struct Image {
    bool present = false;
    Record rec;
};

struct Entry {
    std::string id;
    std::string op;
    Image image;
};

struct Journal {
    std::size_t limit = JOURNAL_LIMIT;
    std::vector<Entry> entries;
};

struct Store {
    std::map<std::string, Record> records;
    long long attempts = 0;
};

bool isDigitChar(char ch);
bool isAlphaChar(char ch);
bool isIdent(const std::string &tok);
bool isTextToken(const std::string &tok);
bool parseIntToken(const std::string &tok, int &value);
int categoryIndex(const std::string &tok);
int goalIndex(const std::string &tok);
int fieldIndex(const std::string &tok);
bool parseLevel(const std::string &tok, int &value);
bool parseMastery(const std::string &tok, int &value);
Lines tokenize(const std::string &line);

Record makeRecord(const std::string &id, const std::string &cat, int level,
                  const std::string &text, int mastery);
int recordCost(const Record &rec);
std::string recordLine(const Record &rec);
const Record *findRecord(const Store &store, const std::string &id);
void putRecord(Store &store, const Record &rec);
bool dropRecord(Store &store, const std::string &id);
std::vector<std::string> sortedIds(const Store &store);
int storeSize(const Store &store);

Image imageOf(const Record *rec);
void journalPush(Journal &journal, const std::string &id, const std::string &op,
                 const Image &image);
void restoreImage(Store &store, const std::string &id, const Image &image);
Lines undoCommand(Store &store, Journal &journal);

Lines doAdd(Store &store, Journal &journal, const Lines &args);
Lines doUpd(Store &store, Journal &journal, const Lines &args);
Lines doDel(Store &store, Journal &journal, const Lines &args);
Lines doQuiz(Store &store, Journal &journal, const Lines &args);

Lines doList(Store &store, const Lines &args);
std::vector<Record> selectRecords(const Store &store, int cat, int lo, int hi);

int goalScore(const Record &rec, int goal);
std::vector<std::pair<int, std::string>> orderedScores(Store &store, int goal);
Lines doRank(Store &store, const Lines &args);
Lines doPlan(Store &store, const Lines &args);

Lines doStats(Store &store, const Lines &args);
int lowerMedian(std::vector<int> values, int total);
std::string progressBand(int mastery);

Lines dispatch(Store &store, Journal &journal, const Lines &tokens);
int run(const Lines &lines);

#endif
