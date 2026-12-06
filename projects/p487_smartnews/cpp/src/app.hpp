#pragma once
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int ID_MAX = 15;
const int INT_MAX_VALUE = 1000000000;
const int MAX_ARTICLES = 128;
const int MAX_PREFS = 128;
const int DEFAULT_WEIGHT = 3000;
const int FRESH_CAP = 10000;
const int HISTORY_LIMIT = 16;
const int SCORE_DIVISOR = 12;
const int QUALITY_WEIGHT = 5;
const int FRESH_WEIGHT = 3;
const int PREF_WEIGHT = 4;

struct Article {
    std::string id;
    std::string topic;
    std::string author;
    int quality;
    int freshness;
    int reads;
};

struct Pref {
    std::string user;
    std::string topic;
    int weight;
};

struct Catalog {
    std::map<std::string, Article> articles;
    std::map<std::pair<std::string, std::string>, Pref> prefs;
    long long nowMs;
};

struct History {
    std::vector<Catalog> states;
    std::vector<std::string> labels;
};

struct Candidate {
    const Article *article;
    int score;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long &out);
bool parseRanged(const std::string &text, int low, int high, int &out);
bool isIdentifier(const std::string &text);
std::string upperOf(const std::string &text);

Catalog makeCatalog();
Article *lookupArticle(Catalog &catalog, const std::string &id);
const Article *lookupArticle(const Catalog &catalog, const std::string &id);
Pref *lookupPref(Catalog &catalog, const std::string &user, const std::string &topic);
int prefWeight(const Catalog &catalog, const std::string &user, const std::string &topic);
int articleCount(const Catalog &catalog);
int prefCount(const Catalog &catalog);

std::string cmdAdd(Catalog &catalog, const std::vector<std::string> &args);
std::string cmdDel(Catalog &catalog, const std::vector<std::string> &args);
std::string cmdPref(Catalog &catalog, const std::vector<std::string> &args);
std::string cmdTouch(Catalog &catalog, const std::vector<std::string> &args);
std::string cmdTick(Catalog &catalog, const std::vector<std::string> &args);

void historyBegin(History &hist, const Catalog &catalog, const std::string &label);
bool historyAbort(History &hist);
int historyDepth(const History &hist);
std::string historyUndo(History &hist, Catalog &catalog);

std::string listTopic(const Catalog &catalog, const std::string &topic);
std::map<std::string, int> countByTopic(const Catalog &catalog);
std::map<std::string, int> countByAuthor(const Catalog &catalog);
int distinctUsers(const Catalog &catalog);
int totalReads(const Catalog &catalog);

int scoreOf(const Article &article, int prefBp);
bool betterRank(const Candidate &left, const Candidate &right);
std::string recommend(const Catalog &catalog, const std::string &user, int limit);

int integerMean(int total, int count);
std::string pickTop(const std::map<std::string, int> &counts);
std::string formatStats(const Catalog &catalog);
