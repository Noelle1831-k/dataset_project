#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int MAX_SETS = 64;
const int MAX_NAME = 24;
const int MAX_CAP = 5000;
const long long MAX_VALUE = 1000000;
const long long MIN_VALUE = -1000000;
const int ACT_NEW = 1;
const int ACT_ADD = 2;
const int ACT_DEL = 3;
const int ACT_SET = 4;

struct Dataset {
    std::string name;
    int cap;
    std::vector<long long> values;
};

struct Action {
    int kind;
    int ds;
    int slot;
    long long oldValue;
    long long newValue;
};

struct App {
    std::vector<Dataset> sets;
    std::vector<Action> hist;
};

struct FreqRow {
    long long value;
    int count;
};

void splitWs(const std::string &line, std::vector<std::string> &tokens);
bool parseIntToken(const std::string &tok, long long &out);
bool validName(const std::string &name);
bool parseCap(const std::string &tok, long long &out);
bool parseValue(const std::string &tok, long long &out);
bool parsePositive(const std::string &tok, long long &out);

int findDs(const App &app, const std::string &name);
int createDs(App &app, const std::string &name, int cap);
void removeDs(App &app, int index);
bool insertAt(Dataset &ds, int index, long long value);
bool removeAt(Dataset &ds, int index, long long &out);
bool setAt(Dataset &ds, int index, long long value, long long &out);

void doNew(App &app, const std::string &name, int cap);
void doAdd(App &app, const std::string &name, long long value);
void doDel(App &app, const std::string &name, long long value);
void doSet(App &app, const std::string &name, int slot, long long value);

void pushAction(App &app, int kind, int ds, int slot, long long oldValue, long long newValue);
bool undoOne(App &app);
int undoMany(App &app, int count);

int lowerBound(const std::vector<long long> &arr, long long target);
int upperBound(const std::vector<long long> &arr, long long target);
void freqTable(const Dataset &ds, bool hasLow, long long low, bool hasHigh, long long high,
               std::vector<FreqRow> &table, long long &matched);
int findFirst(const Dataset &ds, long long value);
int countDistinct(const Dataset &ds);

void rankedEntries(const Dataset &ds, std::vector<FreqRow> &entries);
void printTop(const Dataset &ds, const std::string &name, int count);

long long scaledCents(long long num, long long den);
std::string formatCents(long long cents);
void printStats(const Dataset &ds, const std::string &name);
