#ifndef P214_APP_HPP
#define P214_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

constexpr int MAX_COLS = 8;
constexpr int MAX_NAME = 15;
constexpr int MAX_TABLES = 64;
constexpr long long INT_LIMIT = 1000000000LL;
constexpr std::size_t MAX_HISTORY = 100;

constexpr const char *ERR_SYNTAX = "SYNTAX";
constexpr const char *ERR_BAD_NAME = "BAD_NAME";
constexpr const char *ERR_DUP_COL = "DUP_COL";
constexpr const char *ERR_ARITY = "ARITY";
constexpr const char *ERR_TOO_MANY = "TOO_MANY_COLS";
constexpr const char *ERR_BAD_INT = "BAD_INT";
constexpr const char *ERR_BAD_OP = "BAD_OP";
constexpr const char *ERR_BAD_ARG = "BAD_ARG";
constexpr const char *ERR_BAD_AGG = "BAD_AGG";
constexpr const char *ERR_TABLE_LIMIT = "TABLE_LIMIT";
constexpr const char *ERR_NO_TABLE = "NO_TABLE";
constexpr const char *ERR_TABLE_EXISTS = "TABLE_EXISTS";
constexpr const char *ERR_NO_ROW = "NO_ROW";
constexpr const char *ERR_ROW_EXISTS = "ROW_EXISTS";
constexpr const char *ERR_NO_COL = "NO_COL";
constexpr const char *ERR_NO_HISTORY = "NO_HISTORY";
constexpr const char *ERR_UNKNOWN_CMD = "UNKNOWN_CMD";

struct Row {
    long long id;
    std::vector<long long> vals;
};

struct Table {
    std::string name;
    std::vector<std::string> cols;
    std::vector<Row> rows;
    int colIndex(const std::string &col) const;
    const Row *findRow(long long id) const;
    Row *findRow(long long id);
    void insertRow(long long id, const std::vector<long long> &vals);
    bool removeRow(long long id);
    long long rowCount() const;
};

struct Store {
    std::vector<Table> tables;
    Table *find(const std::string &name);
    const Table *find(const std::string &name) const;
    void addTable(const Table &table);
    long long tableCount() const;
    std::vector<std::string> tableNames() const;
    Store clone() const;
};

struct HistoryEntry {
    Store snapshot;
    std::string label;
};

struct History {
    std::vector<HistoryEntry> items;
    History();
    void record(const Store &store, const std::string &label);
    int trim();
    bool undo(Store &store, std::string &label);
    std::size_t depth() const;
};

struct Stats {
    long long count;
    long long total;
    long long minValue;
    long long maxValue;
    long long mean;
};

struct GroupEntry {
    long long key;
    long long value;
};

struct TopEntry {
    long long id;
    long long value;
};

void fail(const std::string &code);
std::vector<std::string> splitLine(const std::string &line);
bool validName(const std::string &tok);
bool parseInteger(const std::string &tok, long long &out);
bool parseCols(const std::string &tok, std::vector<std::string> &names, std::string &errCode);

void handleCreate(Store &store, History &hist, const std::vector<std::string> &args);
void handleInsert(Store &store, History &hist, const std::vector<std::string> &args);
void handleUpdate(Store &store, History &hist, const std::vector<std::string> &args);
void handleDelete(Store &store, History &hist, const std::vector<std::string> &args);

bool matchOp(long long value, const std::string &op, long long target);
void printRow(const Row &row);
std::vector<long long> filterIds(const Table &table, int idx, const std::string &op, long long target);
void handleFilter(Store &store, History &, const std::vector<std::string> &args);
void handleSort(Store &store, History &, const std::vector<std::string> &args);
void handleTables(Store &store, History &, const std::vector<std::string> &args);

long long valueOf(const Table &table, long long id, int idx);
std::vector<long long> rankedIds(const Table &table, int idx, bool descending);
std::vector<TopEntry> topK(const Table &table, int idx, long long k);
void handleTop(Store &store, History &, const std::vector<std::string> &args);

long long truncDiv(long long total, long long count);
Stats columnStats(const Table &table, int idx);
long long selectAgg(const std::vector<const Row *> &rows, int vidx, const std::string &agg);
std::vector<GroupEntry> groupRows(const Table &table, int gidx, int vidx, const std::string &agg);
void handleStats(Store &store, History &, const std::vector<std::string> &args);
void handleGroup(Store &store, History &, const std::vector<std::string> &args);

#endif
