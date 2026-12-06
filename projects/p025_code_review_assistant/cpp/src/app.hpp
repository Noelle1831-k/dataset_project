#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

#include "core.hpp"

bool proto_is_space(char ch);
std::vector<std::string> proto_words(const std::string &raw);
int proto_parse_count(const std::string &raw);
bool proto_blank(const std::string &line);
void proto_split_head(const std::string &rest, bool &found, std::string &head, std::string &tail);

std::string store_trim_body(const std::string &text);
int store_next_id(const std::map<int, Entry> &entries, int hint);
Entry store_make_entry(int id, const std::string &text, const Report &report);
void store_touch_entry(Entry &ent, const std::string &text, const Report &report);

int history_apply(std::map<int, Entry> &entries, std::vector<HistoryRecord> &stack, int &next_hint, int k);
std::vector<std::string> history_render(const Entry &ent);

void ranking_sort(std::vector<Entry *> &ranked);

struct StatsSummary {
    int count;
    int letters[5];
    int best_id;
    int worst_id;
    int average;
    std::string tally;
};

StatsSummary analytics_summary(const std::map<int, Entry> &entries);

#endif
