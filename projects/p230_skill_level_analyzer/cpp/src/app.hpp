#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

constexpr int MAX_ID = 2000000000;
constexpr int MAX_NAME = 31;
constexpr int MAX_SKILLS = 1000;
constexpr int MAX_HISTORY = 4096;

struct CommandError {
    std::string code;
};

struct Skill {
    int id;
    std::string name;
    int attr;
    int complexity;
    int progression;
};

struct HistoryEntry {
    std::string kind;
    Skill snapshot;
};

struct RankRow {
    int position;
    Skill skill;
    int score;
    std::string tier;
};

struct Stats {
    int count;
    int average;
    int minimum;
    int maximum;
    int median;
    int tiers[5];
};

class Store {
public:
    void clear();
    bool has(int id) const;
    bool get(int id, Skill &out) const;
    bool insert(const Skill &record);
    bool replace(const Skill &record);
    bool remove(int id, Skill &out);
    void values(std::vector<Skill> &out) const;
    int size() const;

private:
    std::map<int, Skill> skills_;
};

class History {
public:
    void clear();
    bool empty() const;
    bool full() const;
    int depth() const;
    bool record_add(const Skill &skill);
    bool record_update(const Skill &snapshot);
    bool record_delete(const Skill &snapshot);
    bool undo(Store &store, std::string &kind, int &skill_id);

private:
    std::vector<HistoryEntry> entries_;
};

std::vector<std::string> split_line(const std::string &line);
std::string trim_line(const std::string &line);
int parse_integer(const std::string &text);
int parse_positive(const std::string &text);
int parse_bounded(const std::string &text, int low, int high);
std::string parse_name(const std::string &text);
std::string parse_tier(const std::string &text);
std::string tier_name(int index);
void require_count(const std::vector<std::string> &tokens, std::size_t expected);

Skill create_skill(Store &store, History &history, const std::vector<std::string> &tokens);
Skill update_skill(Store &store, History &history, const std::vector<std::string> &tokens, Skill &old);
Skill delete_skill(Store &store, History &history, const std::vector<std::string> &tokens);
std::vector<Skill> query_tier(const Store &store, const std::string &wanted);
std::vector<Skill> query_range(const Store &store, int low, int high);
std::vector<RankRow> position_rows(const Store &store, int limit);

int difficulty(const Skill &skill);
std::string tier_for(int score);
int tier_index(int score);
Stats statistics(const Store &store);

#endif
