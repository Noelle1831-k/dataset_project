#pragma once

#include <cstdio>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

using namespace std;

const int MAX_WORDS = 1000;
const int MAX_SCORE = 100;
const int MAX_WEIGHT = 9;
const int DEFAULT_WEIGHT = 5;
const int WORD_CAP = 400;
const int WORD_STEP = 3;
const int BOOKMARK_BONUS = 250;
const int SCORE_SHIFT = 10;
const int MAX_HISTORY = 1000;

struct Article {
    string aid;
    string topic;
    string source;
    int score = 0;
    int words = 0;
    int bookmarked = 0;
};

struct Row {
    string id;
    int rel = 0;
};

struct Record {
    string kind;
    string key;
    string aid;
    int num1 = 0;
    int num2 = 0;
    bool hasOld = false;
    int oldVal = 0;
    Article art;
};

struct History {
    vector<Record> entries;
};

struct Store {
    map<string, Article> articles;
    vector<string> order;
    map<string, int> topicW;
    map<string, int> sourceW;
    int bookmarkCount = 0;
};

struct Engine {
    Store store;
    History hist;
};

vector<string> splitLine(const string &line);
bool isIdent(const string &tok);
bool parseUint(const string &tok, int lo, int hi, int &out);
int parseFlag(const string &tok);
string parseUpper(const string &tok);

void storeInit(Store &st);
bool storeHas(const Store &st, const string &aid);
Article *storeGet(Store &st, const string &aid);
bool storeInsert(Store &st, const Article &art);
bool storeRemove(Store &st, const string &aid, Article &out);
vector<string> storeAllIds(const Store &st);
int storeTopicWeight(const Store &st, const string &topic);
int storeSourceWeight(const Store &st, const string &source);
bool storeSetTopicWeight(Store &st, const string &topic, int weight, int &old);
bool storeSetSourceWeight(Store &st, const string &source, int weight, int &old);
bool storeDropTopicWeight(Store &st, const string &topic, int &old);
bool storeDropSourceWeight(Store &st, const string &source, int &old);
int storeDistinctTopics(const Store &st);
int storeDistinctSources(const Store &st);

int effectiveTopicWeight(const Store &st, const Article &art);
int relevance(const Store &st, const Article &art);
bool rankLess(const Store &st, const Article &left, const Article &right);
vector<Article> topK(const Store &st, int k);
int relOf(const Store &st, const string &aid);

void historyClear(History &hist);
int historyDepth(const History &hist);
bool historyPush(History &hist, const Record &rec);
bool historyCanUndo(const History &hist);
vector<Record> historyTake(History &hist, int count);

Article *findById(Store &st, const string &aid);
vector<string> filterIds(Store &st, const string *topic, const string *source);
vector<string> scanRange(Store &st, int lowWords, int highWords);
vector<Row> listRows(Store &st, const string *topic, const string *source);
vector<string> searchTopicPrefix(Store &st, const string &prefix);
vector<string> detailLines(Store &st, const Article &art);
int countBookmarked(const Store &st);

int meanRelevance(const Store &st);
int maxRelevance(const Store &st);
int minRelevance(const Store &st);
int wordTotal(const Store &st);
vector<pair<string, int>> statsBlock(const Store &st);
vector<string> formatStats(const Store &st);
vector<int> bucketCounts(const Store &st);

string addArticle(Store &st, History &hist, const string &aid, const string &topic,
                  const string &source, int score, int words, int marked);
string updateArticle(Store &st, History &hist, const string &aid, int score, int words);
string deleteArticle(Store &st, History &hist, const string &aid);
string setBookmark(Store &st, History &hist, const string &aid, int flag);
string setPreference(Store &st, History &hist, const string &kind, const string &key, int weight);
string dropPreference(Store &st, History &hist, const string &kind, const string &key);
bool replayRecord(Store &st, const Record &rec);
string undoSteps(Store &st, History &hist, int count);
