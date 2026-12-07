#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <utility>
#include <vector>

const int MAX_CARDS = 64;
const int MAX_TAGS = 3;
const int MAX_HISTORY = 128;

struct Card {
    int id = 0;
    std::string name;
    int qty = 0;
    std::string cond;
    std::string folder;
    std::vector<std::string> tags;
};

struct HistoryEntry {
    std::string kind;
    int id = 0;
    bool had_before = false;
    Card card;
};

struct State {
    std::map<int, Card> cards;
    std::vector<HistoryEntry> history;
};

struct SearchFilter {
    bool any_folder = true;
    std::string folder;
    bool any_tag = true;
    std::string tag;
    bool any_condition = true;
    std::string minimum;
    int min_qty = 0;
};

struct Stats {
    int cards = 0;
    long long qty = 0;
    long long value = 0;
    int available = 0;
    long long avg_value = 0;
    int median_qty = 0;
    std::string folder = "-";
    int folder_qty = 0;
    int tags = 0;
    int undo = 0;
    int cond_counts[6] = {0, 0, 0, 0, 0, 0};
};

std::vector<std::string> split_words(const std::string &line);
bool parse_identifier(const std::string &token, int low, int high, std::string &out);
bool parse_integer(const std::string &token, int low, int high, int &out);
bool parse_condition(const std::string &token, std::string &out);
int condition_score(const std::string &cond);
const std::vector<std::string> &condition_names();
bool parse_tags(const std::string &arg, std::vector<std::string> &out, std::string &error);
bool parse_search_args(const std::vector<std::string> &args, SearchFilter &filter, std::string &error);
bool parse_rank_args(const std::vector<std::string> &args, int &count, std::string &key, std::string &error);
bool parse_update_args(const std::vector<std::string> &args, int &id, std::string &field,
                       std::string &value, std::string &error);

void init_state(State &state);
Card *get_card(State &state, int id);
bool put_card(State &state, const Card &card);
bool delete_card(State &state, int id);
std::vector<Card> all_cards(const State &state);
std::vector<Card> cards_by_id(const State &state);
long long card_value(const Card &card);
std::string tags_text(const Card &card);

void push_history(State &state, const std::string &kind, const Card &card, bool had_before);
bool undo_last(State &state, std::string &kind, int &id);

bool add_card(State &state, int id, const std::string &name, int qty,
              const std::string &cond, const std::string &folder,
              const std::vector<std::string> &tags, long long &value, std::string &error);
bool update_card(State &state, int id, const std::string &field,
                 const std::string &raw_value, std::string &error);
bool remove_card(State &state, int id, std::string &error);

bool matches_card(const Card &card, const SearchFilter &filter);
std::vector<Card> search_cards(const State &state, const SearchFilter &filter);
std::string format_card(const Card &card);

bool rank_less(const Card &left, const Card &right, const std::string &key);
std::vector<Card> rank_cards(const State &state, int count, const std::string &key);
std::string metric_text(const Card &card, const std::string &key);

Stats compute_stats(const State &state);
std::vector<std::string> format_stats(const Stats &stats);

#endif
