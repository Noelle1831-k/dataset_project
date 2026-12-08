#ifndef MODEL_B_COMMON_HPP
#define MODEL_B_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

struct Failure {
    std::string code;
};

struct Card {
    std::string id;
    std::string name;
    std::string condition;
    std::string folder;
    std::string tag;
    i64 qty = 0;
    i64 value = 0;

    i64 score() const;
    std::string line() const;
};

struct Totals {
    i64 cards = 0;
    i64 units = 0;
    i64 value = 0;
    i64 score = 0;
};

std::vector<std::string> splitLine(const std::string &line);
std::string decodeToken(const std::string &token, size_t limit = 31);
i64 decodeInt(const std::string &token, i64 low, i64 high);
std::map<std::string, std::string> parseSearch(const std::vector<std::string> &tokens);

const std::vector<std::string> &conditionNames();
i64 conditionWeight(const std::string &condition);
std::string normalizeCondition(const std::string &raw);
Card buildCard(const std::vector<std::string> &args);
Card applyField(const Card &card, const std::string &field, const std::string &raw);

class Registry {
public:
    void add(const Card &card);
    const Card &requireCard(const std::string &id) const;
    void replace(const Card &card);
    Card remove(const std::string &id);
    std::vector<Card> allCards() const;
    std::map<std::string, i64> conditionCounts() const;
    Totals totals() const;

private:
    std::unordered_map<std::string, Card> cards_;
    std::unordered_map<std::string, std::set<std::string>> folderIndex_;
    std::unordered_map<std::string, std::set<std::string>> tagIndex_;
    void addIndex(const Card &card);
    void dropIndex(const Card &card);
};

struct JournalEntry {
    std::string kind;
    std::string cardId;
    Card card;
    bool hasCard = false;
};

class Journal {
public:
    void record(const std::string &kind, const std::string &id);
    void record(const std::string &kind, const std::string &id, const Card &card);
    size_t depth() const;
    std::vector<JournalEntry> replay(size_t steps);
    void clear();

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &repository, Journal &journal);
    std::vector<std::string> addCard(const std::vector<std::string> &args);
    std::vector<std::string> updateCard(const std::vector<std::string> &args);
    std::vector<std::string> removeCard(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);
    i64 tick() const;
    Registry &repository();
    const Registry &repository() const;

private:
    Registry &repository_;
    Journal &journal_;
    i64 tick_ = 0;
    void undo(const JournalEntry &entry);
};

std::vector<std::string> searchCards(const Registry &registry,
                                     const std::map<std::string, std::string> &query);
std::vector<std::string> reportLines(const Registry &registry, i64 tick);

struct Response {
    std::vector<std::string> lines;
    bool stop = false;
};

Response route(OperationEngine &engine, const std::vector<std::string> &tokens);
int run(std::istream &input, std::ostream &output);
}  // namespace engine

#endif
