#include "common.h"

static int cmp_rank(const void *left, const void *right) {
    const Session *a = *(Session *const *)left;
    const Session *b = *(Session *const *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->sid != b->sid) {
        return a->sid < b->sid ? -1 : 1;
    }
    return 0;
}

StatusCode srch_decode_filter(const TokenVec *tv, char *skill_out, size_t cap,
                              int64_t *min_minutes, int64_t *min_score, Err *err) {
    StatusCode rc = lex_require_arity(tv, 4, err);
    if (rc != ST_OK) {
        return rc;
    }
    if (strcmp(tv->tokens[1], "any") == 0) {
        snprintf(skill_out, cap, "%s", "any");
    } else {
        rc = lex_skill(tv->tokens[1], skill_out, cap, err);
        if (rc != ST_OK) {
            return rc;
        }
    }
    if ((rc = lex_int(tv->tokens[2], 0, 100000, min_minutes, err)) != ST_OK) {
        return rc;
    }
    if ((rc = lex_int(tv->tokens[3], 0, 10000, min_score, err)) != ST_OK) {
        return rc;
    }
    return ST_OK;
}

StatusCode srch_filter(Registry *registry, const char *skill,
                       int64_t min_minutes, int64_t min_score, Err *err) {
    int matched = 0;
    for (int index = 0; index < registry->count; index++) {
        Session *session = &registry->items[index];
        if (strcmp(skill, "any") != 0 && strcmp(session->skill, skill) != 0) {
            continue;
        }
        if (session->minutes < min_minutes || session->score < min_score) {
            continue;
        }
        matched++;
    }
    Session **rows = NULL;
    if (matched > 0) {
        rows = (Session **)malloc(sizeof(Session *) * (size_t)matched);
        if (rows == NULL) {
            err_set(err, "RANGE");
            return ST_BAD_ARG;
        }
        int slot = 0;
        for (int index = 0; index < registry->count; index++) {
            Session *session = &registry->items[index];
            if (strcmp(skill, "any") != 0 && strcmp(session->skill, skill) != 0) {
                continue;
            }
            if (session->minutes < min_minutes || session->score < min_score) {
                continue;
            }
            rows[slot] = session;
            slot++;
        }
        qsort(rows, (size_t)matched, sizeof(Session *), cmp_rank);
    }
    printf("COUNT %d\n", matched);
    for (int index = 0; index < matched; index++) {
        char buffer[256];
        dom_row(rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
    }
    free(rows);
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *registry, int64_t k, Err *err) {
    if (registry->count == 0) {
        err_set(err, "EMPTY");
        return ST_EMPTY;
    }
    Session **rows = (Session **)malloc(sizeof(Session *) * (size_t)registry->count);
    if (rows == NULL) {
        err_set(err, "RANGE");
        return ST_BAD_ARG;
    }
    for (int index = 0; index < registry->count; index++) {
        rows[index] = &registry->items[index];
    }
    qsort(rows, (size_t)registry->count, sizeof(Session *), cmp_rank);
    int64_t limit = (int64_t)registry->count < k ? (int64_t)registry->count : k;
    for (int64_t index = 0; index < limit; index++) {
        Session *session = rows[index];
        printf("RANK %" PRId64 " id=%" PRId64 " score=%" PRId64 " lang=%s\n",
               index + 1, session->sid, session->score, session->lang);
    }
    free(rows);
    return ST_OK;
}
