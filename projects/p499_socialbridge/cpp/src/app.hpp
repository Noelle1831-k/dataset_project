#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Profile {
    std::string id;
    std::string role;
    std::string field;
    int score;
    int cap;
};

struct Request {
    std::string rid;
    std::string student;
    std::string pro;
    std::string status;
};

struct Message {
    int seq;
    std::string sender;
    std::string receiver;
    std::string text;
};

struct State {
    std::vector<Profile> profiles;
    std::vector<Request> requests;
    std::vector<Message> messages;
    int next_request;
    int next_message;
};

struct Action {
    std::string kind;
    std::string ident;
    std::string old_field;
    std::string old_role;
    int old_score;
    int old_cap;
    int seq;
};

struct History {
    std::vector<Action> records;
};

struct RankingRow {
    std::string id;
    int accepted;
    int score;
};

bool is_ident(const std::string &tok);
bool is_field(const std::string &tok);
bool is_role(const std::string &tok);
bool parse_int(const std::string &tok, int &value);
bool in_range(const std::string &tok, int low, int high, int &value);
std::string normalize_text(const std::vector<std::string> &words, bool &ok);
std::vector<std::string> split_line(const std::string &line);
std::string trim_copy(const std::string &line);
int compare_ident(const std::string &left, const std::string &right);

void init_state(State &state);
void add_profile(State &state, const std::string &id, const std::string &role,
                 const std::string &field, int score, int cap);
Profile *get_profile(State &state, const std::string &id);
const Profile *get_profile(const State &state, const std::string &id);
bool remove_profile(State &state, const std::string &id);
std::string add_request(State &state, const std::string &student,
                        const std::string &pro);
Request *get_request(State &state, const std::string &rid);
Request *find_pair_request(State &state, const std::string &left,
                           const std::string &right);
int accepted_for(State &state, const std::string &id);
int accepted_for_pro(State &state, const std::string &pro_id);
bool has_reference(State &state, const std::string &id);
int add_message(State &state, const std::string &sender,
                const std::string &receiver, const std::string &text);
bool remove_message(State &state, int seq);
bool accepted_pair(State &state, const std::string &left,
                   const std::string &right);

void record_add_profile(History &history, const std::string &id);
void record_update_profile(History &history, const std::string &id,
                           const std::string &field, int score, int cap);
void record_delete_profile(History &history, const Profile &profile);
void record_new_request(History &history, const std::string &rid);
void record_response(History &history, const std::string &rid);
void record_message(History &history, int seq);
void apply_inverse(State &state, const Action &action);
int undo_history(State &state, History &history, int amount);

std::string cmd_add_profile(State &state, History &history,
                            const std::vector<std::string> &args);
std::string cmd_update_profile(State &state, History &history,
                               const std::vector<std::string> &args);
std::string cmd_delete_profile(State &state, History &history,
                               const std::vector<std::string> &args);
std::string cmd_new_request(State &state, History &history,
                            const std::vector<std::string> &args);
std::string cmd_respond_request(State &state, History &history,
                                const std::vector<std::string> &args);
std::string cmd_send_message(State &state, History &history,
                             const std::vector<std::string> &args);

std::string search_profiles(State &state, const std::string &role,
                            const std::string &field, int minimum);
std::string run_search(State &state, const std::vector<std::string> &args);
std::string inbox_for(State &state, const std::string &id);
std::string run_inbox(State &state, const std::vector<std::string> &args);

std::vector<RankingRow> professional_rows(State &state, int limit);
std::string render_ranking(State &state, int limit);
std::string run_rank(State &state, const std::vector<std::string> &args);

std::string top_field(State &state);
std::string run_stats(State &state, const std::vector<std::string> &args);

std::string dispatch(State &state, History &history,
                     const std::vector<std::string> &tokens);
int main_loop();

#endif
