#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_LEN 17
#define ROLE_LEN 8
#define FIELD_LEN 13
#define STATUS_LEN 9
#define TEXT_LEN 61
#define KIND_LEN 16
#define MAX_TOKENS 64
#define MAX_PROFILES 512
#define MAX_REQUESTS 1024
#define MAX_MESSAGES 1024
#define MAX_HISTORY 4096

typedef struct {
    char id[ID_LEN];
    char role[ROLE_LEN];
    char field[FIELD_LEN];
    int score;
    int cap;
} Profile;

typedef struct {
    char rid[ID_LEN];
    char student[ID_LEN];
    char pro[ID_LEN];
    char status[STATUS_LEN];
} Request;

typedef struct {
    int seq;
    char sender[ID_LEN];
    char receiver[ID_LEN];
    char text[TEXT_LEN];
} Message;

typedef struct {
    Profile profiles[MAX_PROFILES];
    Request requests[MAX_REQUESTS];
    Message messages[MAX_MESSAGES];
    int profile_count;
    int request_count;
    int message_count;
    int next_request;
    int next_message;
} State;

typedef struct {
    char kind[KIND_LEN];
    char ident[ID_LEN];
    char old_field[FIELD_LEN];
    char old_role[ROLE_LEN];
    int old_score;
    int old_cap;
    int seq;
} Action;

typedef struct {
    Action items[MAX_HISTORY];
    int count;
} History;

bool is_ident(const char *tok);
bool is_field(const char *tok);
bool is_role(const char *tok);
bool parse_int(const char *tok, int *value);
bool in_range(const char *tok, int low, int high, int *value);
bool normalize_text(char **words, int count, char *out);
char *trim_line(char *line);
int split_line(char *line, char **tokens, int max_tokens);
void set_text(char *dest, size_t cap, const char *source);

void init_state(State *state);
bool add_profile(State *state, const char *id, const char *role,
                 const char *field, int score, int cap);
Profile *find_profile(State *state, const char *id);
bool remove_profile(State *state, const char *id);
bool add_request(State *state, const char *student, const char *pro,
                 char *rid_out);
Request *find_request(State *state, const char *rid);
Request *find_pair_request(State *state, const char *left,
                           const char *right);
bool remove_request(State *state, const char *rid);
int accepted_for(State *state, const char *id);
int accepted_for_pro(State *state, const char *pro_id);
bool has_reference(State *state, const char *id);
int add_message(State *state, const char *sender, const char *receiver,
                const char *text);
bool remove_message(State *state, int seq);
bool accepted_pair(State *state, const char *left, const char *right);

void init_history(History *history);
void record_add_profile(History *history, const char *id);
void record_update_profile(History *history, const char *id,
                           const char *field, int score, int cap);
void record_delete_profile(History *history, const Profile *profile);
void record_new_request(History *history, const char *rid);
void record_response(History *history, const char *rid);
void record_message(History *history, int seq);
void apply_inverse(State *state, const Action *action);
int undo_history(State *state, History *history, int amount);

void cmd_add_profile(State *state, History *history, char **args, int nargs);
void cmd_update_profile(State *state, History *history, char **args, int nargs);
void cmd_delete_profile(State *state, History *history, char **args, int nargs);
void cmd_new_request(State *state, History *history, char **args, int nargs);
void cmd_respond_request(State *state, History *history, char **args, int nargs);
void cmd_send_message(State *state, History *history, char **args, int nargs);

void run_search(State *state, char **args, int nargs);
void run_inbox(State *state, char **args, int nargs);
void run_rank(State *state, char **args, int nargs);
void run_stats(State *state, char **args, int nargs);

void dispatch(State *state, History *history, char **tokens, int count);
int main(void);

#endif
