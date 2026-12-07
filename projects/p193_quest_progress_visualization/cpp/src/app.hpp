#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

using ll = long long;

const int MAX_ABS = 1000000000;
const int MAX_QUESTS = 256;
const int MAX_HISTORY = 64;
const int TARGET_MIN = 1;
const int TARGET_MAX = 1000;
const int REWARD_MIN = 0;
const int REWARD_MAX = 10000;
const int PRIORITY_MIN = 1;
const int PRIORITY_MAX = 100;
const int ACT_MAX = 1000;

struct Quest {
    int qid;
    int target;
    int reward;
    int priority;
    int progress;
};

struct State {
    std::vector<Quest> quests;
    std::vector<std::vector<Quest>> history;
};

struct ViewRequest {
    std::string mode;
    ll value;
    bool has_value;
};

struct QuestStats {
    int total;
    int active;
    int done;
    int done_reward;
    int pending_reward;
    int avg_pct;
    int best_id;
};

std::vector<std::string> split_tokens(const std::string &line);
bool parse_int(const std::string &text, ll &value);
bool numeric_args(const std::vector<std::string> &tokens, int count,
                  std::vector<ll> &values);
bool parse_view(const std::vector<std::string> &tokens, ViewRequest &request);
bool within(ll value, int low, int high);

Quest make_quest(int qid, int target, int reward, int priority);
int quest_percent(const Quest &quest);
const char *quest_status(const Quest &quest);
int find_index(const State &state, int qid);
Quest *get_quest(State &state, int qid);
const Quest *get_quest(const State &state, int qid);
void clamp_progress(Quest &quest);

void history_record(State &state);
bool history_undo(State &state);
void history_clear(State &state);
bool history_available(const State &state);
std::size_t history_depth(const State &state);
std::size_t latest_snapshot_size(const State &state);

bool valid_fields(ll target, ll reward, ll priority);
std::string add_quest(State &state, int qid, int target, int reward, int priority);
std::string update_quest(State &state, int qid, int target, int reward, int priority);
std::string apply_act(State &state, int qid, int amount);
std::string remove_quest(State &state, int qid);

std::string progress_bar(int percent);
std::string format_quest(const Quest &quest);
bool quest_matches(const Quest &quest, const std::string &mode);
std::vector<Quest> select_quests(const State &state, const std::string &mode);
std::vector<std::string> render_list(const State &state, const std::string &mode);
std::string render_one(const State &state, int qid);

bool quest_rank_less(const Quest &left, const Quest &right);
std::vector<Quest> ordered_quests(const State &state);
const Quest *best_quest(const State &state);
std::vector<Quest> top_quests(const State &state, int limit);
std::vector<std::string> render_rank(const State &state, int limit);

QuestStats collect_stats(const State &state);
std::string format_stats(const State &state);

#endif
