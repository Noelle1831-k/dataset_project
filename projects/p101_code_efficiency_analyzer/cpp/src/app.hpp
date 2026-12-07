#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace eff {

const int MAX_RECORDS = 4096;
const int MAX_HISTORY = 4096;
const int MAX_ID = 16;
const int MAX_NAME = 20;
const long long MAX_N = 1000000LL;
const long long MAX_OPS = 100000000LL;
const long long MAX_SPACE = 100000000LL;
const long long INT_CEIL = 1000000000000000LL;
const long long FULL_POINTS = 10000LL;

struct Record {
  std::string rid;
  std::string name;
  long long n;
  long long ops;
  long long space;

  Record();
  Record(const std::string &id, const std::string &label, long long nVal,
         long long opsVal, long long spaceVal);
  Record copy() const;
  long long get(const std::string &field) const;
  void set(const std::string &field, long long value);
};

struct Entry {
  std::string kind;
  std::string rid;
  std::string field;
  long long oldValue;
  Record record;
  bool hasRecord;

  Entry();
};

struct Store {
  std::vector<Record> items;

  Store();
  int count() const;
  int findIndex(const std::string &rid) const;
  Record *find(const std::string &rid);
  bool insert(const Record &record);
  Record removeAt(int index);
  bool restore(const Record &record);
  std::vector<Record> ordered() const;
};

struct History {
  std::vector<Entry> entries;

  History();
  int depth() const;
  bool push(const Entry &entry);
  bool pop(Entry &out);
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &token, long long &out);
bool validId(const std::string &token);
bool validName(const std::string &token);
std::string fieldOf(const std::string &token);
bool inMetricBounds(const std::string &field, long long value);

Entry makeAddEntry(const std::string &rid);
Entry makeUpdateEntry(const std::string &rid, const std::string &field, long long oldValue);
Entry makeDeleteEntry(const Record &record);

long long workPerElement(const Record &record);
long long spacePerElement(const Record &record);
long long timePoints(const Record &record);
long long spacePoints(const Record &record);
long long scoreOf(const Record &record);
std::string gradeOf(const Record &record);
std::string bandOf(const Record &record);
long long metricValue(const Record &record, const std::string &field);

void cmdAdd(Store &store, History &history, const std::vector<std::string> &args);
void cmdUpdate(Store &store, History &history, const std::vector<std::string> &args);
void cmdDel(Store &store, History &history, const std::vector<std::string> &args);
void cmdUndo(Store &store, History &history, const std::vector<std::string> &args);
void cmdQuery(Store &store, const std::vector<std::string> &args);
void cmdRank(Store &store, const std::vector<std::string> &args);
void cmdStats(Store &store, const std::vector<std::string> &args);

}  // namespace eff

#endif
