#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define PLAYER_ID_MAX 16
#define GAME_CODE_MAX 8
#define MAX_PLAYERS 256
#define MAX_SCORES 4096
#define MAX_UNDO 4096
#define MAX_TOKENS 16
#define MAX_RESPONSE_LINES 64
#define RESPONSE_LINE_MAX 192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_RANGE,
    ST_SYNTAX
} StatusCode;

typedef enum {
    STRAT_AGGRO = 0,
    STRAT_BALANCED,
    STRAT_DEFENSIVE
} Strategy;

typedef struct {
    char player_id[PLAYER_ID_MAX + 1];
    char game_code[GAME_CODE_MAX + 1];
    int64_t skill_bp;
    Strategy strategy;
    int64_t matches;
    int64_t total;
    int64_t best;
    int64_t last;
} Player;

typedef struct {
    char game_code[GAME_CODE_MAX + 1];
    int64_t value;
} ScoreEntry;

typedef struct {
    Player players[MAX_PLAYERS];
    int player_count;
    ScoreEntry scores[MAX_SCORES];
    int score_count;
} Registry;

typedef enum {
    UNDO_REGISTER = 0,
    UNDO_RECORD
} UndoKind;

typedef struct {
    UndoKind kind;
    char player_id[PLAYER_ID_MAX + 1];
    char game_code[GAME_CODE_MAX + 1];
    int64_t score;
    int64_t matches;
    int64_t total;
    int64_t best;
    int64_t last;
} UndoEntry;

typedef struct {
    UndoEntry entries[MAX_UNDO];
    int count;
} Journal;

typedef struct {
    char player_id[PLAYER_ID_MAX + 1];
    int64_t score;
} RankedPlayer;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t min;
    int64_t max;
    int64_t outliers;
} ScoreStats;

typedef struct {
    char lines[MAX_RESPONSE_LINES][RESPONSE_LINE_MAX];
    int line_count;
    bool stop;
} Response;

int lex_split(char *line, char *tokens[], int max_tokens);
bool lex_identifier(const char *text);
bool lex_game_code(const char *text);
bool lex_strategy_token(const char *text);
bool lex_number(const char *text, int64_t *value);
StatusCode lex_checked(const char *text, int64_t low, int64_t high,
                       int64_t *value);
bool lex_command_shape(int argc, char *argv[]);
const char *lex_status_text(StatusCode status);

bool dom_parse_strategy(const char *text, Strategy *strategy);
const char *dom_strategy_name(Strategy strategy);
int64_t dom_player_average(const Player *player);
int64_t dom_projection(const Player *player, int64_t table_size);
bool dom_apply_score(Player *player, int64_t score, int64_t table_size);

void reg_init(Registry *reg);
int reg_count(const Registry *reg);
bool reg_has(const Registry *reg, const char *player_id);
Player *reg_find(Registry *reg, const char *player_id);
Player *reg_add(Registry *reg, const char *player_id, const char *game_code,
                int64_t skill_bp, Strategy strategy);
bool reg_remove(Registry *reg, const char *player_id);
int reg_players_for_game(Registry *reg, const char *game_code,
                         Player **out, int capacity);
bool reg_append_score(Registry *reg, const char *game_code, int64_t score);
bool reg_pop_score(Registry *reg, const char *game_code, int64_t *score);

StatusCode ops_register(Registry *reg, Journal *journal, const char *player_id,
                        const char *game_code, int64_t skill_bp,
                        Strategy strategy, char *out, size_t cap);
StatusCode ops_record(Registry *reg, Journal *journal, const char *player_id,
                      int64_t score, int64_t table_size,
                      char *out, size_t cap);
StatusCode ops_predict(Registry *reg, const char *player_id,
                       int64_t table_size, char *out, size_t cap);

void jrn_init(Journal *journal);
void jrn_record_register(Journal *journal, const char *player_id);
void jrn_record_score(Journal *journal, const char *player_id,
                      const char *game_code, int64_t score, int64_t matches,
                      int64_t total, int64_t best, int64_t last);
int jrn_remaining(const Journal *journal);
bool jrn_replay_depth(const Journal *journal, int64_t requested);
int jrn_rollback(Registry *reg, Journal *journal, int64_t steps);

int srch_range_scores(Registry *reg, const char *game_code,
                      int64_t low, int64_t high,
                      int64_t *values, int capacity);
int srch_rank_players(Registry *reg, const char *game_code,
                      RankedPlayer *ranking, int capacity);
int srch_top_k(RankedPlayer *ranking, int count, int64_t limit);

void met_score_stats(const int64_t *values, int count, ScoreStats *stats);
void met_format_stats(const char *game_code, int player_count,
                      const ScoreStats *stats, char *out, size_t cap);
void met_format_inspect(const Player *player, char *out, size_t cap);
void met_format_rollback(int64_t requested, int64_t remaining,
                         char *out, size_t cap);
