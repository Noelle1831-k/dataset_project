#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>

struct Character {
    int id;
    std::string name;
    std::string cls;
    int power;
    int synergy;
};

struct Snapshot {
    std::vector<Character> roster;
    std::vector<int> party;
};

struct Store {
    std::vector<Character> roster;
    std::vector<int> party;

    void reset();
    int find(int id) const;
    Character *get(int id);
    bool remove(int id);
    std::vector<int> partySorted() const;
};

struct History {
    std::vector<Snapshot> frames;

    void reset();
    void trim();
    void push(const Store &store);
    bool undo(Store &store);
};

struct ScoreParts {
    int total;
    int base;
    int pair;
    int bonus;
};

struct RosterStats {
    int count;
    int sum;
    int mean;
    int low;
    int high;
    int classes;
};

struct PartyResult {
    int score;
    std::vector<int> ids;
};

struct QueryKind {
    bool ok;
    std::string mode;
    std::string cls;
};

struct AddArgs {
    int id;
    std::string name;
    std::string cls;
    int power;
    int synergy;
};

struct SetArgs {
    int id;
    int power;
    int synergy;
};

bool tokenize(const std::string &line, std::vector<std::string> &tokens);
bool parseInt(const std::string &text, long long &value);
bool validClass(const std::string &cls);
bool validName(const std::string &name);
bool inRange(long long value, long long low, long long high);
bool parseAdd(const std::vector<std::string> &tokens, AddArgs &out);
bool parseSet(const std::vector<std::string> &tokens, SetArgs &out);
bool parseMaxsize(const std::vector<std::string> &tokens, long long &value);
bool parseTop(const std::vector<std::string> &tokens, long long &value);

ScoreParts evaluateParty(const std::vector<Character> &roster, const std::vector<int> &party);
RosterStats rosterStats(const std::vector<Character> &roster);

std::vector<Character> topK(const std::vector<Character> &roster, int k);
PartyResult buildParty(const std::vector<Character> &roster, int maxsize);

bool matchesClass(const Character &ch, const std::string &cls);
std::vector<Character> byClass(const std::vector<Character> &roster, const std::string &cls);
std::vector<int> partyIds(const Store &store);
QueryKind queryKind(const std::vector<std::string> &tokens);

std::vector<std::string> addCharacter(Store &store, History &history, const std::vector<std::string> &tokens);
std::vector<std::string> deleteCharacter(Store &store, History &history, const std::vector<std::string> &tokens);
std::vector<std::string> updateCharacter(Store &store, History &history, const std::vector<std::string> &tokens);
std::vector<std::string> formParty(Store &store, History &history, const std::vector<std::string> &tokens);
std::vector<std::string> evalParty(const Store &store);
std::vector<std::string> undoAction(Store &store, History &history, const std::vector<std::string> &tokens);

std::string formatChar(const std::string &prefix, const Character &ch);
std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &tokens);
int main();
