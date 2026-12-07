#ifndef QUICKLEARN_APP_HPP
#define QUICKLEARN_APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_CARDS = 3000;
const int HISTORY_LIMIT = 32;
const int ID_MAX = 24;
const int K_LIMIT = 3000;

struct Card {
    std::string cid;
    std::string category;
    int difficulty;
    int minutes;
    int score;
    std::string title;

    Card();
    Card(const std::string &id, const std::string &cat, int diff,
         int mins, int sc, const std::string &ttl);
    int density() const;
};

struct Store {
    std::vector<Card> cards;

    Store();
    int count() const;
    int indexOf(const std::string &cid) const;
    Card *find(const std::string &cid);
    const Card *find(const std::string &cid) const;
    bool insert(const Card &card);
    bool remove(const std::string &cid);
    void restore(const std::vector<Card> &snapshot);
};

struct History {
    std::vector<std::vector<Card> > snapshots;

    History();
    void push(const std::vector<Card> &cards);
    bool pop(std::vector<Card> *out);
    int depth() const;
};

struct Plan {
    std::vector<Card> picks;
    int used;
    int total;

    Plan();
};

struct CategoryRow {
    std::string name;
    int count;
    int minutes;

    CategoryRow(const std::string &n, int c, int m);
};

/* parser.cpp */
std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &tok, int *out);
bool parseRange(const std::string &tok, int lo, int hi, int *out);
bool parseId(const std::string &tok, std::string *out);
bool parseCategory(const std::string &tok, std::string *out);
std::string joinTitle(const std::vector<std::string> &tokens, std::size_t start);

/* mutations.cpp */
std::string addCard(Store &store, const Card &card);
std::string updateCard(Store &store, const std::string &cid, int difficulty,
                       int minutes, int score, const std::string &title,
                       bool hasTitle);
std::string deleteCard(Store &store, const std::string &cid);
bool validateTitle(const std::string &title);

/* query.cpp */
bool matchesCategory(const Card &card, const std::string &category);
bool matchesScore(const Card &card, int minScore);
std::vector<Card> select(const Store &store, const std::string &category,
                         int minScore);
std::vector<std::string> distinctCategories(const Store &store);
std::vector<Card> cardsInCategory(const Store &store,
                                  const std::string &category);

/* ranking.cpp */
bool rankCompare(const Card &a, const Card &b);
bool densityCompare(const Card &a, const Card &b);
std::vector<Card> rankCards(std::vector<Card> cards);
std::vector<Card> topCards(const Store &store, int k,
                           const std::string &category, int minScore);
Plan buildPlan(const Store &store, int budget);

/* analytics.cpp */
int totalMinutes(const std::vector<Card> &cards);
int totalScore(const std::vector<Card> &cards);
int meanScore(int total, int count);
int medianScore(std::vector<Card> cards);
std::vector<int> difficultyHistogram(const std::vector<Card> &cards);
std::vector<CategoryRow> categoryRows(const Store &store);
std::vector<std::string> renderStats(const Store &store);

/* main.cpp */
int runSession();

#endif
