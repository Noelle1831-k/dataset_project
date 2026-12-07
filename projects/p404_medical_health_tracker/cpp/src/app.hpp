#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace app {

struct Record {
    long long id;
    long long date;
    long long steps;
    long long sleep;
    long long calories;
    long long stress;

    Record(long long key = 0, long long day = 0, long long move = 0,
           long long rest = 0, long long food = 0, long long tension = 0);
    int score() const;
};

struct Action {
    std::string kind;
    long long id;
    std::string field;
    long long oldValue;
    Record saved;
};

class State {
public:
    std::map<long long, Record> records;
    std::vector<Action> history;

    Record *get(long long id);
    bool contains(long long id) const;
    void put(const Record &record);
    bool remove(long long id);
    std::size_t count() const;
    std::vector<Record> allRecords() const;
};

bool isInteger(const std::string &token);
bool parseInteger(const std::string &token, long long &value);
bool parseDate(const std::string &token, long long &value);
bool parseBounded(const std::string &token, long long low, long long high,
                  long long &value);
std::vector<std::string> splitLine(const std::string &line);
std::string fieldName(const std::string &token);
int daysInMonth(int year, int month);

std::string cmdAdd(State &state, const std::vector<std::string> &args);
std::string cmdUpdate(State &state, const std::vector<std::string> &args);
std::string cmdDel(State &state, const std::vector<std::string> &args);

void pushHistory(State &state, const Action &action);
std::string cmdUndo(State &state, long long count);

std::string formatRecord(const Record &record);
std::vector<Record> selectRange(const State &state, long long start,
                                long long end);
std::vector<std::string> cmdList(State &state,
                                 const std::vector<std::string> &args);

long long metricValue(const Record &record, const std::string &metric);
std::vector<std::string> cmdRank(State &state,
                                 const std::vector<std::string> &args);

long long medianValue(std::vector<long long> values);
std::vector<std::string> cmdStats(State &state,
                                  const std::vector<std::string> &args);

}
