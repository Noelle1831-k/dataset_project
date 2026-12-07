#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Column {
    std::string name;
    std::string type;
};

struct Row {
    std::vector<std::string> cells;
};

struct Dataset {
    std::string name;
    std::string fmt;
    std::vector<Column> cols;
    std::vector<Row> rows;
};

struct Store {
    std::map<std::string, Dataset> datasets;
    std::vector<std::map<std::string, Dataset> > history;
};

const int MAX_DS = 16;
const int MAX_COLS = 8;
const int MAX_ROWS = 256;
const int MAX_HISTORY = 16;

std::vector<std::string> tokenizeLine(const std::string &line);
bool validName(const std::string &tok);
bool validFormat(const std::string &tok);
bool validType(const std::string &tok);
bool parseIndex(const std::string &tok, int *out);
bool parseK(const std::string &tok, int *out);
bool coerceCell(const std::string &raw, const std::string &ctype, std::string *out);

Store makeStore();
Dataset *findDs(Store &state, const std::string &name);
int countDs(const Store &state);
Dataset *createDs(Store &state, const std::string &name, const std::string &fmt);
int findCol(const Dataset &ds, const std::string &cname);
void addCol(Dataset &ds, const std::string &cname, const std::string &ctype);
int addRow(Dataset &ds, const std::vector<std::string> &cells);
const std::string &getCell(const Dataset &ds, int ridx, int cidx);
void setCell(Dataset &ds, int ridx, int cidx, const std::string &value);
int deleteRow(Dataset &ds, int ridx);
Dataset cloneDs(const Dataset &ds);

std::string cmdDs(Store &state, const std::vector<std::string> &args);
std::string cmdCol(Store &state, const std::vector<std::string> &args);
std::string cmdRow(Store &state, const std::vector<std::string> &args);
std::string cmdSet(Store &state, const std::vector<std::string> &args);
std::string cmdDelrow(Store &state, const std::vector<std::string> &args);

void pushHistory(Store &state);
std::string cmdUndo(Store &state, const std::vector<std::string> &args);

uint32_t fnv1a(const std::string &text);
std::string cellText(const std::string &raw, const std::string &ctype, const std::string &fmt);
bool selectCols(const Dataset &ds, const std::string &spec, std::vector<int> *out);
std::string renderPayload(const Dataset &ds, const std::string &fmt, const std::vector<int> &indices);
std::string cmdConv(Store &state, const std::vector<std::string> &args);

int compareCells(const std::string &rawA, const std::string &rawB, const std::string &ctype, bool desc);
std::vector<int> orderRows(const Dataset &ds, int cidx, bool desc);
bool parseOrder(const std::string &tok, bool *desc);
std::string joinIndices(const std::vector<int> &indices);
std::string cmdSort(Store &state, const std::vector<std::string> &args);
std::string cmdTop(Store &state, const std::vector<std::string> &args);

long long truncDiv(long long num, long long den);
void collectInts(const Dataset &ds, std::vector<long long> *values, int *nulls);
long long medianOf(std::vector<long long> values);
std::string cmdStat(Store &state, const std::vector<std::string> &args);

std::string dispatch(Store &state, const std::vector<std::string> &tokens);

#endif
