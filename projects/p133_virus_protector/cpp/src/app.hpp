#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

const int STATUS_DETECTED = 0;
const int STATUS_QUARANTINED = 1;
const int STATUS_REMOVED = 2;
const int STATUS_ALL = 3;

struct Threat {
    std::string ident;
    std::string name;
    int severity;
    long long size;
    int status;
};

struct Store {
    std::vector<Threat> records;
    bool contains(const std::string &ident) const;
    Threat *find(const std::string &ident);
    void add(const std::string &ident, const std::string &name, int severity, long long size);
    void drop(const std::string &ident);
    void restore(const Threat &threat);
    long long total() const;
};

struct JournalEntry {
    bool created;
    std::string ident;
    Threat before;
};

struct History {
    std::vector<JournalEntry> entries;
    void recordCreate(const std::string &ident);
    void recordChange(const Threat &threat);
    bool canUndo(int count) const;
    bool undo(Store &store, int count);
};

std::vector<std::string> tokenize(const std::string &line);
bool isValidId(const std::string &text);
bool isValidName(const std::string &text);
bool parseIntStrict(const std::string &text, long long &value);
bool parseSeverity(const std::string &text, int &value);
bool parseSize(const std::string &text, long long &value);
int parseStatusToken(const std::string &text);
bool parseLimit(const std::string &text, int &value);
std::string statusName(int status);

struct Mutations {
    Store &store;
    History &history;
    Mutations(Store &storeRef, History &historyRef);
    std::string scan(const std::string &ident, const std::string &name, int severity, long long size);
    std::string update(const std::string &ident, int severity, long long size);
    std::string isolate(const std::string &ident);
    std::string purge(const std::string &ident);
    std::string undo(int count);
};

bool comesBefore(const Threat &left, const Threat &right);
std::vector<Threat> rankThreats(std::vector<Threat> records);
std::vector<Threat> topK(std::vector<Threat> records, int limit);
std::vector<Threat> selectStatus(const std::vector<Threat> &records, int status);
std::vector<std::string> audit(Store &store, int status, int limit);
std::string summarize(Store &store);
