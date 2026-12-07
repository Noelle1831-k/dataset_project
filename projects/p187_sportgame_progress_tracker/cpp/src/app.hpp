#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

struct CommandError {
  std::string code;
  explicit CommandError(const std::string &text) : code(text) {}
};

struct Entry {
  long long sid;
  std::string sport;
  std::string game;
  long long score;
  long long minutes;
  long long stat;
  long long seq;
};

struct HistRecord {
  std::string kind;
  long long sid;
  bool hasOld;
  Entry oldEntry;
  bool hasSnap;
  std::map<long long, Entry> snap;
};

struct Tracker {
  std::map<long long, Entry> entries;
  std::vector<HistRecord> hist;
  long long seq;
};

const long long MIN_ID = 1;
const long long MAX_ID = 999999;
const long long MIN_SCORE = 0;
const long long MAX_SCORE = 1000;
const long long MIN_MINUTES = 0;
const long long MAX_MINUTES = 600;
const long long MIN_STAT = 0;
const long long MAX_STAT = 100;
const long long MIN_RANK = 1;
const long long MAX_RANK = 1000;
const std::size_t MAX_ENTRIES = 5000;
const std::size_t MAX_HISTORY = 200;

long long parseInteger(const std::string &token);
long long parseBounded(const std::string &token, long long low, long long high);
std::string parseWord(const std::string &token, const std::string &code,
                      std::size_t maxLen, bool digits);
void expectArity(const std::vector<std::string> &tokens, std::size_t count);
std::vector<std::string> splitTokens(const std::string &line);

Tracker newTracker();
long long nextSeq(Tracker &tracker);
Entry *findEntry(Tracker &tracker, long long sid);
bool isFull(const Tracker &tracker);
void putEntry(Tracker &tracker, const Entry &entry);
void dropEntry(Tracker &tracker, long long sid);
std::map<long long, Entry> snapshotStore(const Tracker &tracker);
void restoreStore(Tracker &tracker, const std::map<long long, Entry> &snap);
void clearStore(Tracker &tracker);
void pushHistory(Tracker &tracker, const HistRecord &record);

std::string addEntry(Tracker &tracker, const std::vector<std::string> &tokens);
std::string updateEntry(Tracker &tracker, const std::vector<std::string> &tokens);
std::string deleteEntry(Tracker &tracker, const std::vector<std::string> &tokens);
std::string resetAll(Tracker &tracker);

std::string undoLast(Tracker &tracker);
std::size_t historyDepth(const Tracker &tracker);
bool canUndo(const Tracker &tracker);
std::string describeRecord(const HistRecord &record);

std::vector<Entry> filterBySport(Tracker &tracker, const std::string &sport);
std::vector<Entry> filterByGame(Tracker &tracker, const std::string &sport,
                                const std::string &game);
std::vector<Entry> filterByScore(Tracker &tracker, const std::string &sport,
                                 long long floorScore);
std::vector<Entry> selectGame(Tracker &tracker, const std::string &sport,
                              const std::string &game, bool hasGame);
std::size_t countBySport(Tracker &tracker, const std::string &sport);
std::vector<std::string> distinctGames(Tracker &tracker, const std::string &sport);

long long compositeOf(const Entry &entry);
bool compareEntries(const Entry &left, const Entry &right);
std::vector<Entry> sortCandidates(const std::vector<Entry> &candidates);
std::vector<std::string> rankCommand(Tracker &tracker,
                                    const std::vector<std::string> &tokens);

long long safeDen(long long value);
long long meanOf(long long total, long long n);
long long medianOf(const std::vector<long long> &scores, long long n);
struct Aggregate {
  long long n;
  long long minTotal;
  long long scoreTotal;
  long long meanScore;
  long long medianScore;
  long long bestScore;
  long long elite;
  long long eff;
};
Aggregate summarize(const std::vector<Entry> &entries);
std::string statsCommand(Tracker &tracker, const std::vector<std::string> &tokens);

#endif
