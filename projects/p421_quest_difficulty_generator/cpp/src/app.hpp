#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Quest {
    std::string qid;
    int tier;
    int enemy;
    int skill;
    int time;
    Quest();
    Quest(const std::string &id, int level, int foes, int craft, int limit);
    Quest clone() const;
};

struct Store {
    int capacity;
    std::map<std::string, Quest> quests;
    Store();
    void reset(int cap);
    int count() const;
    bool has(const std::string &qid) const;
    Quest *get(const std::string &qid);
    const Quest *get(const std::string &qid) const;
    bool put(const Quest &quest);
    bool remove(const std::string &qid);
    std::vector<Quest> values() const;
};

struct HistoryEntry {
    std::string action;
    Quest before;
    std::string qid;
    bool hasBefore;
    HistoryEntry(const std::string &act, const Quest *snapshot, const std::string &id);
};

struct History {
    std::vector<HistoryEntry> entries;
    History();
    void clear();
    int depth() const;
    void record(const std::string &action, const Quest *before, const std::string &qid);
    bool undo(Store &store, std::string &action, std::string &qid);
};

std::vector<std::string> tokenize(const std::string &line);
bool valid_id(const std::string &text);
bool parse_int(const std::string &text, int &value);
bool parse_range(const std::string &text, int low, int high, int &value, std::string &error);
bool parse_field(const std::string &text, std::string &field);
void field_range(const std::string &field, int &low, int &high);
bool parse_command(const std::vector<std::string> &tokens, std::string &command);
bool parse_tier_spec(const std::string &text, int &tier, std::string &error);

int calculate_score(int tier, int enemy, int skill, int time);
std::string grade_for(int score);
int quest_score(const Quest &quest);
std::vector<Quest> sort_for_ranking(std::vector<Quest> quests);
std::vector<Quest> top_k(std::vector<Quest> quests, int limit);
std::string rank_lines(const std::vector<Quest> &quests, int limit);

std::string format_quest(const Quest &quest);
bool query_one(Store &store, const std::vector<std::string> &args, std::string &message, std::string &error);
bool list_quests(Store &store, const std::vector<std::string> &args, std::string &message, std::string &error);

bool add_quest(Store &store, History &history, const std::vector<std::string> &args, std::string &message, std::string &error);
bool update_quest(Store &store, History &history, const std::vector<std::string> &args, std::string &message, std::string &error);
bool delete_quest(Store &store, History &history, const std::vector<std::string> &args, std::string &message, std::string &error);

std::vector<int> collect_scores(Store &store);
int median_of(std::vector<int> scores);
std::string stats_report(Store &store);

#endif
