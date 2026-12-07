#pragma once

#include <map>
#include <set>
#include <string>
#include <vector>

const int IDEA_CAP = 200;
const int LINK_CAP = 400;
const int HISTORY_CAP = 200;

struct Idea {
    int id;
    int page;
    std::string kind;
    std::string color;
    std::string label;
    int weight;
};

struct Link {
    int left;
    int right;
    int strength;
};

struct HistoryEntry {
    std::string action;
    Idea idea;
    Idea old;
    int left;
    int right;
    int oldStrength;
    bool existed;
};

struct Store {
    std::map<int, Idea> ideas;
    std::set<int> seen;
    std::vector<Link> links;
    std::vector<HistoryEntry> history;
};

struct RankRow {
    int id;
    int score;
};

struct Stats {
    int count;
    int sum;
    int avg;
    int median;
    int min;
    int max;
    int colors;
    int idea;
    int map;
    int flow;
    int diagram;
};

Store makeStore();
bool hasIdea(const Store &store, int ideaId);
Idea *findIdea(Store &store, int ideaId);
const Idea *findIdea(const Store &store, int ideaId);
std::string createIdea(Store &store, int ideaId, int page, const std::string &kind,
                       const std::string &color, const std::string &label, int weight);
bool removeIdea(Store &store, int ideaId, Idea &removed);
void restoreIdea(Store &store, const Idea &idea);
int findLinkIndex(const Store &store, int left, int right);
int linkStrength(const Store &store, int left, int right);
bool addLink(Store &store, int left, int right, int strength, int &oldStrength);
void removeLink(Store &store, int left, int right);
void setLink(Store &store, int left, int right, int strength);

void splitLine(const std::string &line, std::string &command, std::vector<std::string> &tokens);
bool parseStrict(const std::string &text, int low, int high, int &value);
bool isToken(const std::string &text);
bool validKind(const std::string &text);
bool argCount(const std::vector<std::string> &tokens, int expected);
bool validateIdea(const std::string &page, const std::string &kind,
                  const std::string &color, const std::string &label,
                  const std::string &weight);
bool validateField(const std::string &field, const std::string &value);

void remember(Store &store, const HistoryEntry &entry);
std::string undoLast(Store &store);
std::string doCreate(Store &store, int ideaId, int page, const std::string &kind,
                     const std::string &color, const std::string &label, int weight);
std::string doUpdate(Store &store, int ideaId, const std::string &field, const std::string &value);
std::string doDelete(Store &store, int ideaId);
std::string doLink(Store &store, int left, int right, int strength);

std::vector<Idea> ideasOnPage(const Store &store, int page);
bool matchesText(const Idea &idea, const std::string &text);
std::vector<Idea> findMatches(const Store &store, int page, const std::string &text);
int inboundStrength(const Store &store, int ideaId);
int activeLinks(const Store &store);

int weightScore(const Idea &idea);
int ideaScore(const Store &store, const Idea &idea);
std::vector<RankRow> rankPage(const Store &store, int page, int limit, const std::string &kind);
std::vector<std::string> formatRank(const std::vector<RankRow> &rows);

Stats pageStatistics(const Store &store, int page);
std::string formatStats(const Store &store, int page);
