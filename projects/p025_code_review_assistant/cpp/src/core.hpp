#ifndef CORE_HPP
#define CORE_HPP

#include <map>
#include <string>
#include <vector>

#include "algo.hpp"

struct HistoryPoint {
    int rev;
    int chars;
    int millis;
};

struct Entry {
    int id;
    std::string text;
    int rev;
    std::vector<HistoryPoint> history;
    Report report;
};

struct HistoryRecord {
    std::string op;
    int id;
    bool has_before;
    Entry before;
};

struct EngineError {
    std::string code;
};

class Engine {
public:
    Engine();
    std::vector<std::string> add(const std::string &text);
    std::vector<std::string> update(const std::string &raw_id, const std::string &text);
    std::vector<std::string> remove(const std::string &raw_id);
    std::vector<std::string> undo(const std::string &raw_k);
    std::vector<std::string> review(const std::string &raw_id);
    std::vector<std::string> score(const std::string &raw_id);
    std::vector<std::string> top(const std::string &raw_n);
    std::vector<std::string> history_of(const std::string &raw_id);
    std::vector<std::string> stats();
    int alloc_id();
    int parse_id(const std::string &raw);
    int require_count(const std::string &raw);
    Entry *get(const std::string &raw_id);
    void push(const std::string &op, int id, bool has_before, const Entry &before);

private:
    std::map<int, Entry> entries;
    std::vector<HistoryRecord> stack;
    int next_hint;
};

std::vector<std::string> rules_lines();
std::vector<std::string> help_lines();
std::vector<std::string> dispatch(Engine &engine, const std::string &line);
bool is_blank(const std::string &line);
std::vector<std::string> words(const std::string &raw);
int parse_count(const std::string &raw);


#endif
