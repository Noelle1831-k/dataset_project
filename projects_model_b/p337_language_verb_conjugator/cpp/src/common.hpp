#pragma once
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, Syntax };

struct LexError {
    Status code;
    explicit LexError(Status value) : code(value) {}
};

struct Verb {
    std::string ident;
    std::string lemma;
    std::string lang;
    std::string group;
    std::string stem;
    int irregular = 0;
    i64 score = 0;
    int drills = 0;
    int seq = 0;
};

struct RegistrySnapshot {
    int counter = 0;
    std::unordered_map<std::string, Verb> records;
};

struct Registry {
    std::unordered_map<std::string, Verb> records;
    int counter = 0;
    bool add(Verb verb);
    Verb *get(const std::string &ident);
    bool remove(const std::string &ident);
    std::vector<Verb> records_list() const;
    int count() const;
    RegistrySnapshot snapshot() const;
    void restore(const RegistrySnapshot &snap);
};

struct JournalEntry {
    int seq;
    std::string action;
    RegistrySnapshot snap;
};

struct Journal {
    std::vector<JournalEntry> entries;
    int serial = 0;
    void record(const std::string &action, const RegistrySnapshot &snapshot);
    int depth() const;
    bool rollback(Registry &registry, std::string &line);
};

struct Tokenized {
    std::string command;
    std::unordered_map<std::string, std::string> pairs;
};

struct Result {
    bool ok;
    std::vector<std::string> lines;
};

Tokenized tokenize(const std::string &line);
void require_keys(const Tokenized &input, std::initializer_list<const char *> names);
int parse_integer(const Tokenized &input, const std::string &key, int low, int high);
bool valid_id(const std::string &value);
bool valid_word(const std::string &value, size_t minimum = 2);
std::string status_code(Status status);

bool group_is_valid(const std::string &lang, const std::string &group);
std::string mastery(i64 score);
std::string conjugate(const Verb &verb, const std::string &tense, int person);
i64 drill_gain(int person, int irregular);
Verb make_verb(const std::string &ident, const std::string &lemma,
               const std::string &lang, const std::string &group,
               const std::string &stem, int irregular);

class OperationEngine {
public:
    explicit OperationEngine(Registry &registry, Journal &journal);
    Result create(const Tokenized &input);
    Result drill(const Tokenized &input);
    Result update(const Tokenized &input);
    Result erase(const Tokenized &input);
private:
    Registry &registry_;
    Journal &journal_;
};

class SearchService {
public:
    explicit SearchService(Registry &registry);
    Result handle(const Tokenized &input);
private:
    Registry &registry_;
    void validate_common(const Tokenized &input, std::initializer_list<const char *> extra);
    Result filter(const Tokenized &input);
    Result rank(const Tokenized &input);
    Result view(const Tokenized &input);
};

class MetricsCalculator {
public:
    MetricsCalculator(Registry &registry, Journal &journal);
    Result report();
private:
    Registry &registry_;
    Journal &journal_;
};
}
