#ifndef VIDEOHIGHLIGHTER_COMMON_H
#define VIDEOHIGHLIGHTER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ID_CAP 17
#define MAX_TOKENS 12
#define MAX_VIDEOS 64
#define MAX_SEGMENTS 1000
#define SEGMENT_LINE_CAP 4096
#define MAX_ABS 1000000000LL
#define DURATION_MIN 1000LL
#define DURATION_MAX 3600000LL
#define SCORE_MIN 0LL
#define SCORE_MAX 10000LL
#define SEGMENT_MIN_MS 100LL

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_TYPE_ERROR,
    ST_RANGE_ERROR,
    ST_NOT_FOUND,
    ST_EXISTS,
    ST_EMPTY
} StatusCode;

typedef struct {
    char sid[ID_CAP];
    int64_t start;
    int64_t end;
    int64_t score;
} Segment;

typedef struct {
    char video_id[ID_CAP];
    int64_t duration;
    Segment *segments;
    int seg_count;
    int seg_cap;
} Video;

typedef struct {
    Video *videos;
    int video_count;
    int video_cap;
} Registry;

typedef struct {
    Registry *snapshots;
    int count;
    int capacity;
} Journal;

typedef struct {
    const Segment *items[MAX_SEGMENTS];
    int count;
    int64_t used;
} Reel;

typedef struct {
    const Video *video;
    int64_t total;
    int count;
} RankRow;

typedef struct {
    Registry registry;
    Journal journal;
} EngineCtx;

/* lexer.c */
int lex_tokenize(char *line, char **tokens, int max_tokens);
StatusCode lex_parse_int(const char *token, int64_t *value);
bool lex_valid_id(const char *token);
bool lex_exact_arity(int count, int expected);
bool lex_arity_between(int count, int low, int high);

/* domain.c */
void dom_init_video(Video *video, const char *video_id, int64_t duration);
void dom_free_video(Video *video);
void dom_clone_video(Video *dest, const Video *source);
void dom_init_segment(Segment *segment, const char *sid, int64_t start,
                      int64_t end, int64_t score);
bool dom_add_segment(Video *video, const Segment *segment);
bool dom_remove_segment(Video *video, const char *sid);
Segment *dom_find_segment(Video *video, const char *sid);
int64_t dom_total_score(const Video *video);
bool dom_valid_duration(int64_t duration);
bool dom_valid_score(int64_t score);
bool dom_valid_interval(int64_t start, int64_t end, int64_t duration);

/* registry.c */
void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_clone(Registry *dest, const Registry *source);
bool reg_add_video(Registry *registry, Video *video);
Video *reg_find_video(Registry *registry, const char *video_id);
const Video *reg_find_video_const(const Registry *registry, const char *video_id);
int reg_video_count(const Registry *registry);
int64_t reg_segment_count(const Registry *registry);

/* journal.c */
void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
bool jrn_rollback(Journal *journal, Registry *registry, int steps);

/* search.c */
bool srch_conflict(const Segment *left, const Segment *right);
void srch_select_reel(const Video *video, int64_t budget, Reel *reel);
int srch_rank(const Registry *registry, int top_k, int64_t min_total, int min_segments,
              RankRow *rows, int row_cap);

/* metrics.c */
int64_t met_mean(int64_t total, int count);
void met_format_registered(const Video *video, char *line, size_t cap);
void met_format_added(const Video *video, const Segment *segment, char *line, size_t cap);
void met_format_updated(const Video *video, const Segment *segment, char *line, size_t cap);
void met_format_removed(const Video *video, const char *sid, char *line, size_t cap);
void met_format_rollback(int steps, const Registry *registry, char *line, size_t cap);
void met_format_reel(const Video *video, const Reel *reel, char *line, size_t cap);
void met_format_rank(const RankRow *row, int rank, char *line, size_t cap);

/* ops.c */
void ops_init(EngineCtx *engine);
void ops_free(EngineCtx *engine);
StatusCode ops_dispatch(EngineCtx *engine, char **tokens, int token_count);

#endif
