#include "common.h"

static StatusCode ops_fail(StatusCode status) {
    switch (status) {
        case ST_SYNTAX:
            printf("ERR SYNTAX\n");
            break;
        case ST_BAD_ARG:
            printf("ERR ARG\n");
            break;
        case ST_TYPE_ERROR:
            printf("ERR TYPE\n");
            break;
        case ST_RANGE_ERROR:
            printf("ERR RANGE\n");
            break;
        case ST_NOT_FOUND:
            printf("ERR NOTFOUND\n");
            break;
        case ST_EXISTS:
            printf("ERR EXISTS\n");
            break;
        case ST_EMPTY:
            printf("ERR EMPTY\n");
            break;
        default:
            break;
    }
    return status;
}

static StatusCode ops_register(EngineCtx *engine, char **tokens, int count) {
    if (!lex_exact_arity(count, 3)) {
        return ops_fail(ST_SYNTAX);
    }
    if (!lex_valid_id(tokens[1])) {
        return ops_fail(ST_BAD_ARG);
    }
    int64_t duration = 0;
    StatusCode status = lex_parse_int(tokens[2], &duration);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    if (!dom_valid_duration(duration)) {
        return ops_fail(ST_RANGE_ERROR);
    }
    if (reg_find_video(&engine->registry, tokens[1]) != NULL) {
        return ops_fail(ST_EXISTS);
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ops_fail(ST_EMPTY);
    }
    Video video;
    dom_init_video(&video, tokens[1], duration);
    if (!reg_add_video(&engine->registry, &video)) {
        dom_free_video(&video);
        return ops_fail(ST_EMPTY);
    }
    char line[SEGMENT_LINE_CAP];
    met_format_registered(&video, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode ops_add(EngineCtx *engine, char **tokens, int count) {
    if (!lex_exact_arity(count, 6)) {
        return ops_fail(ST_SYNTAX);
    }
    if (!lex_valid_id(tokens[1]) || !lex_valid_id(tokens[2])) {
        return ops_fail(ST_BAD_ARG);
    }
    int64_t start = 0;
    int64_t end = 0;
    int64_t score = 0;
    StatusCode status = lex_parse_int(tokens[3], &start);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    status = lex_parse_int(tokens[4], &end);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    status = lex_parse_int(tokens[5], &score);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    Video *video = reg_find_video(&engine->registry, tokens[1]);
    if (video == NULL) {
        return ops_fail(ST_NOT_FOUND);
    }
    if (!dom_valid_interval(start, end, video->duration) || !dom_valid_score(score)) {
        return ops_fail(ST_RANGE_ERROR);
    }
    if (dom_find_segment(video, tokens[2]) != NULL) {
        return ops_fail(ST_EXISTS);
    }
    if (video->seg_count >= MAX_SEGMENTS) {
        return ops_fail(ST_RANGE_ERROR);
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ops_fail(ST_EMPTY);
    }
    Segment segment;
    dom_init_segment(&segment, tokens[2], start, end, score);
    if (!dom_add_segment(video, &segment)) {
        return ops_fail(ST_RANGE_ERROR);
    }
    char line[SEGMENT_LINE_CAP];
    met_format_added(video, &segment, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode ops_update(EngineCtx *engine, char **tokens, int count) {
    if (!lex_exact_arity(count, 4)) {
        return ops_fail(ST_SYNTAX);
    }
    if (!lex_valid_id(tokens[1]) || !lex_valid_id(tokens[2])) {
        return ops_fail(ST_BAD_ARG);
    }
    int64_t score = 0;
    StatusCode status = lex_parse_int(tokens[3], &score);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    if (!dom_valid_score(score)) {
        return ops_fail(ST_RANGE_ERROR);
    }
    Video *video = reg_find_video(&engine->registry, tokens[1]);
    if (video == NULL) {
        return ops_fail(ST_NOT_FOUND);
    }
    Segment *segment = dom_find_segment(video, tokens[2]);
    if (segment == NULL) {
        return ops_fail(ST_NOT_FOUND);
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ops_fail(ST_EMPTY);
    }
    segment->score = score;
    char line[SEGMENT_LINE_CAP];
    met_format_updated(video, segment, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode ops_remove(EngineCtx *engine, char **tokens, int count) {
    if (!lex_exact_arity(count, 3)) {
        return ops_fail(ST_SYNTAX);
    }
    if (!lex_valid_id(tokens[1]) || !lex_valid_id(tokens[2])) {
        return ops_fail(ST_BAD_ARG);
    }
    Video *video = reg_find_video(&engine->registry, tokens[1]);
    if (video == NULL || dom_find_segment(video, tokens[2]) == NULL) {
        return ops_fail(ST_NOT_FOUND);
    }
    if (!jrn_record(&engine->journal, &engine->registry)) {
        return ops_fail(ST_EMPTY);
    }
    dom_remove_segment(video, tokens[2]);
    char line[SEGMENT_LINE_CAP];
    met_format_removed(video, tokens[2], line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode ops_rollback(EngineCtx *engine, char **tokens, int count) {
    if (!lex_exact_arity(count, 2)) {
        return ops_fail(ST_SYNTAX);
    }
    int64_t steps = 0;
    StatusCode status = lex_parse_int(tokens[1], &steps);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    if (steps < 1 || steps > 1000) {
        return ops_fail(ST_RANGE_ERROR);
    }
    if (!jrn_rollback(&engine->journal, &engine->registry, (int)steps)) {
        return ops_fail(ST_EMPTY);
    }
    char line[SEGMENT_LINE_CAP];
    met_format_rollback((int)steps, &engine->registry, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode ops_report(EngineCtx *engine, char **tokens, int count) {
    if (!lex_exact_arity(count, 3)) {
        return ops_fail(ST_SYNTAX);
    }
    if (!lex_valid_id(tokens[1])) {
        return ops_fail(ST_BAD_ARG);
    }
    int64_t budget = 0;
    StatusCode status = lex_parse_int(tokens[2], &budget);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    const Video *video = reg_find_video_const(&engine->registry, tokens[1]);
    if (video == NULL) {
        return ops_fail(ST_NOT_FOUND);
    }
    if (budget < 100 || budget > video->duration) {
        return ops_fail(ST_RANGE_ERROR);
    }
    Reel reel;
    srch_select_reel(video, budget, &reel);
    if (reel.count == 0) {
        return ops_fail(ST_EMPTY);
    }
    char line[SEGMENT_LINE_CAP];
    met_format_reel(video, &reel, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}

static StatusCode ops_leaderboard(EngineCtx *engine, char **tokens, int count) {
    if (!lex_arity_between(count, 2, 4)) {
        return ops_fail(ST_SYNTAX);
    }
    int64_t top_k = 0;
    StatusCode status = lex_parse_int(tokens[1], &top_k);
    if (status != ST_OK) {
        return ops_fail(status);
    }
    int64_t min_total = 0;
    int64_t min_segments = 0;
    if (count >= 3) {
        status = lex_parse_int(tokens[2], &min_total);
        if (status != ST_OK) {
            return ops_fail(status);
        }
    }
    if (count == 4) {
        status = lex_parse_int(tokens[3], &min_segments);
        if (status != ST_OK) {
            return ops_fail(status);
        }
    }
    if (top_k < 1 || top_k > 100) {
        return ops_fail(ST_RANGE_ERROR);
    }
    if (min_total < 0 || min_total > 1000000000LL) {
        return ops_fail(ST_RANGE_ERROR);
    }
    if (min_segments < 0 || min_segments > 1000) {
        return ops_fail(ST_RANGE_ERROR);
    }
    RankRow rows[MAX_VIDEOS];
    int row_count = srch_rank(&engine->registry, (int)top_k, min_total,
                              (int)min_segments, rows, MAX_VIDEOS);
    if (row_count == 0) {
        printf("OK EMPTY\n");
        return ST_OK;
    }
    char line[SEGMENT_LINE_CAP];
    int index = 0;
    for (; index < row_count; index += 1) {
        met_format_rank(&rows[index], index + 1, line, sizeof(line));
        printf("%s\n", line);
    }
    return ST_OK;
}

void ops_init(EngineCtx *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

void ops_free(EngineCtx *engine) {
    jrn_free(&engine->journal);
    reg_free(&engine->registry);
}

StatusCode ops_dispatch(EngineCtx *engine, char **tokens, int token_count) {
    if (strcmp(tokens[0], "REGISTER") == 0) {
        return ops_register(engine, tokens, token_count);
    }
    if (strcmp(tokens[0], "ADD") == 0) {
        return ops_add(engine, tokens, token_count);
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        return ops_update(engine, tokens, token_count);
    }
    if (strcmp(tokens[0], "REMOVE") == 0) {
        return ops_remove(engine, tokens, token_count);
    }
    if (strcmp(tokens[0], "ROLLBACK") == 0) {
        return ops_rollback(engine, tokens, token_count);
    }
    if (strcmp(tokens[0], "REPORT") == 0) {
        return ops_report(engine, tokens, token_count);
    }
    if (strcmp(tokens[0], "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, tokens, token_count);
    }
    return ops_fail(ST_SYNTAX);
}
