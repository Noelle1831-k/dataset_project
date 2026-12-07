#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <cmath>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

struct Entry {
    int id;
    std::string service;
    std::string username;
    std::string password;
    int score;
    int64_t fingerprint;
    Entry();
    Entry(int ident, const std::string &svc, const std::string &user, const std::string &secret);
    Entry copy() const;
};

int scorePassword(const std::string &password);
int64_t fingerprintOf(const std::string &password);

struct Vault {
    std::map<int, Entry> entries;
    bool contains(int ident) const;
    Entry *get(int ident);
    void put(const Entry &entry);
    void remove(int ident);
    std::vector<Entry> allEntries() const;
    int count() const;
};

struct HistoryRecord {
    int id;
    bool hadBefore;
    Entry before;
};

struct History {
    std::vector<HistoryRecord> records;
    void record(int ident, const Entry *before);
    int size() const;
    bool pop(HistoryRecord &out);
};

std::vector<std::string> splitFields(const std::string &line);
bool isToken(const std::string &value);
bool parseIntToken(const std::string &token, int low, int high, int &out);

std::string addAccount(Vault &vault, History &history, const std::vector<std::string> &tokens);
std::string updateAccount(Vault &vault, History &history, const std::vector<std::string> &tokens);
std::string deleteAccount(Vault &vault, History &history, const std::vector<std::string> &tokens);
std::string rollback(Vault &vault, History &history, const std::vector<std::string> &tokens);

std::string showAccount(Vault &vault, int ident);
std::vector<std::string> listAccounts(Vault &vault, int minScore, const std::string *prefix);
std::string riskFlags(Vault &vault, const Entry &entry);

std::vector<std::string> rankReport(Vault &vault, const std::vector<std::string> &tokens);
std::vector<Entry> rankedEntries(Vault &vault, int limit);
std::string rankRow(int position, const Entry &entry);

std::string statsReport(Vault &vault);
int medianScore(const std::vector<int> &values);

#endif
