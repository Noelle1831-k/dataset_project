#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

const int UNIT_NAME_MAX = 24;
const int BATCH_MAX = 12;
const long long VALUE_MAX = 100000000LL;
const long long FACTOR_MIN = 1LL;
const long long FACTOR_MAX = 1000000LL;
const long long OFFSET_ABS = 1000000LL;
const int CONV_LIMIT = 50;

struct Unit {
    std::string name;
    std::string dim;
    long long factor;
    long long offset;
    bool builtin;
};

struct ConvRecord {
    std::string src;
    std::string dst;
    long long value;
    long long out;
};

struct UndoEntry {
    std::string kind;
    Unit rec;
};

/* parser.cpp */
std::vector<std::string> splitLine(const std::string &line);
bool parseSignedInt(const std::string &tok, long long *out);
bool parseName(const std::string &tok, std::string *out);
bool parseDim(const std::string &tok, std::string *out);

/* store.cpp */
class Store {
public:
    Store();
    void seed();
    Unit *get(const std::string &name);
    bool exists(const std::string &name);
    bool isBuiltin(const std::string &name);
    void insert(const std::string &name, const std::string &dim, long long factor,
                long long offset, bool builtin);
    bool remove(const std::string &name, Unit *removed);
    std::vector<Unit> allUnits();
    std::vector<Unit> dimUnits(const std::string &dim);
    int dimCount();
private:
    std::vector<Unit> units;
};

/* ranking.cpp */
int dimRank(const std::string &dim);
int compareUnits(const Unit &left, const Unit &right);
std::vector<Unit> sortUnits(const std::vector<Unit> &records);
std::vector<Unit> topFactors(const std::vector<Unit> &records, int k);
void extremes(const std::vector<Unit> &records, long long *low, long long *high);
long long scaledDiv(long long num, long long den, bool *ok);

/* mutations.cpp */
std::string checkUnitArgs(long long factor, long long offset);
std::string defineUnit(Store &store, const std::string &name, const std::string &dim,
                       long long factor, long long offset);
std::string removeUnit(Store &store, const std::string &name);
bool convertValue(Store &store, long long value, const std::string &src,
                  const std::string &dst, long long *out, std::string *err);
bool batchValues(Store &store, const std::string &src, const std::string &dst,
                 const std::vector<long long> &values, std::vector<long long> *results,
                 std::string *err);

/* history.cpp */
class UnitHistory {
public:
    UnitHistory();
    void recordDefine(const Unit &rec);
    void recordRemove(const Unit &rec);
    void recordConv(const std::string &src, const std::string &dst, long long value,
                    long long out);
    int undo(Store &store, int count);
    std::vector<ConvRecord> recent(int count);
    int convCount();
    int undone;
private:
    std::vector<UndoEntry> log;
    std::vector<ConvRecord> convs;
};

/* query.cpp */
std::vector<Unit> selectUnits(Store &store, const std::string &dim, bool filtered);
std::string formatUnit(const Unit &rec);
std::string listUnits(Store &store, const std::string &dim, bool filtered);
std::vector<Unit> scanFactor(Store &store, const std::string &dim, long long low,
                             long long high);
int countMatches(Store &store, const std::string &dim, long long low, long long high);

/* analytics.cpp */
int countUnits(Store &store);
std::map<std::string, int> dimStats(Store &store);
void factorSpan(Store &store, long long *low, long long *high);
std::string formatStats(Store &store, UnitHistory &hist);
std::string formatDimReport(Store &store);

/* main.cpp */
std::string dispatch(Store &store, UnitHistory &hist, const std::string &line,
                     bool *quit);

#endif
