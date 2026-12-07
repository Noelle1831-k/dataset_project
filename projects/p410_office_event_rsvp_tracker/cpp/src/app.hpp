#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

const int MAX_EVENTS = 100;
const int MAX_GUESTS = 300;
const int MAX_ACTIONS = 1600;
const int STATUS_YES = 0;
const int STATUS_NO = 1;
const int STATUS_MAYBE = 2;
const int STATUS_PENDING = 3;
const int ACT_EVENT = 1;
const int ACT_INVITE = 2;
const int ACT_RSVP = 3;

struct Guest {
    char id[13];
    int tier;
    int status;
    int party;
    int ts;
};

struct Event {
    char id[17];
    char name[25];
    int capacity;
    int start;
    Guest guests[MAX_GUESTS];
    int guest_count;
};

struct Action {
    int kind;
    char eid[17];
    char guest[13];
    int prev_status;
    int prev_party;
    int prev_ts;
};

struct State {
    Event events[MAX_EVENTS];
    int event_count;
    Action actions[MAX_ACTIONS];
    int action_count;
};

int split_tokens(const std::string &line, std::string *parts, int cap);
bool is_name_token(const std::string &text, int limit);
bool parse_int(const std::string &text, long long low, long long high, long long *out);
int status_index(const std::string &text);
int parse_status(const std::string &text, bool allow_pending);
const char *status_name(int index);

void state_init(State *state);
void copy_text(char *dst, size_t size, const std::string &src);
Event *find_event(State *state, const char *eid);
Guest *find_guest(Event *event, const char *gid);
bool add_event(State *state, const Event *event);
bool remove_event(State *state, const char *eid);
bool add_guest(Event *event, const Guest *guest);
bool remove_guest(Event *event, const char *gid);

std::string handle_event(State *state, const std::string *parts, int count);
std::string handle_invite(State *state, const std::string *parts, int count);
std::string handle_rsvp(State *state, const std::string *parts, int count);

void push_action(State *state, const Action *action);
bool apply_inverse(State *state, const Action *action);
int undo(State *state, int count);
std::string handle_undo(State *state, const std::string *parts, int count);

std::vector<std::string> handle_list(State *state, const std::string *parts, int count);
std::vector<std::string> handle_rank(State *state, const std::string *parts, int count);

struct Tally {
    int yes;
    int no;
    int maybe;
    int pending;
    int headcount;
    int max_party;
};

void tally_event(const Event *event, Tally *tally);
int safe_ratio(int numerator, int denominator, int scale);
std::string stats_line(const Event *event);
std::vector<std::string> handle_stats(State *state, const std::string *parts, int count);
std::vector<std::string> handle_cal(State *state, const std::string *parts, int count);

#endif
