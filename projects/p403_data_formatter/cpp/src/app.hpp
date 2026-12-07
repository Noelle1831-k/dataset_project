#pragma once

#include <string>
#include <vector>

struct Record {
    int id;
    std::string name;
    int score;
    std::string city;
    int active;
};

class Store {
public:
    const Record *find(int id) const;
    Record *find(int id);
    void add(const Record &record);
    bool remove(int id);
    std::size_t size() const;
    std::vector<Record> allRecords() const;
    std::vector<Record> snapshot() const;
    void restore(const std::vector<Record> &snapshot);

private:
    std::vector<Record> records;
};

class History {
public:
    void record(const Store &store);
    bool canUndo() const;
    bool undo(Store &store);
    void discard();
    std::size_t depth() const;
    void clear();

private:
    std::vector<std::vector<Record>> snapshots;
};

void splitLine(const std::string &line, std::string &command, std::vector<std::string> &args);
bool parseInteger(const std::string &text, long long &value);
bool isWord(const std::string &text);
bool parseId(const std::string &text, int &value);
bool parseScore(const std::string &text, int &value);
bool parseActive(const std::string &text, int &value);
bool parsePct(const std::string &text, int &value);

std::string addRecord(Store &store, History &history, const std::vector<std::string> &args);
std::string updateRecord(Store &store, History &history, const std::vector<std::string> &args);
std::string deleteRecord(Store &store, History &history, const std::vector<std::string> &args);
std::string formatData(Store &store, History &history, const std::vector<std::string> &args);

std::vector<std::string> queryRecords(const Store &store, const std::vector<std::string> &args);
std::vector<std::string> rankRecords(const Store &store, const std::vector<std::string> &args);
std::vector<std::string> statsReport(const Store &store);
