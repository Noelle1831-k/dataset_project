#include "common.h"

static int sort_id(const void *left_ptr, const void *right_ptr) {
    const Enemy *left = *(const Enemy *const *)left_ptr;
    const Enemy *right = *(const Enemy *const *)right_ptr;
    return strcmp(left->ident, right->ident);
}

static int sort_top(const void *left_ptr, const void *right_ptr) {
    const Enemy *left = *(const Enemy *const *)left_ptr;
    const Enemy *right = *(const Enemy *const *)right_ptr;
    if (left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    int64_t left_rank = dom_kind_rank(left->kind);
    int64_t right_rank = dom_kind_rank(right->kind);
    if (left_rank != right_rank) {
        return left_rank > right_rank ? -1 : 1;
    }
    return strcmp(left->ident, right->ident);
}

void srch_enemies(const Registry *reg, const ParsedLine *parsed) {
    static const char *required[] = {"mode"};
    static const char *optional[] = {"type", "status", "minhp"};
    const char *bad = lex_require(parsed, required, 1, optional, 3);
    const char *kind = lex_get(parsed, "type");
    const char *status = lex_get(parsed, "status");
    int64_t minhp = 0;
    if (bad != NULL) {
        printf("ERR %s\n", bad);
        return;
    }
    if ((kind != NULL && !dom_valid_kind(kind)) ||
        (status != NULL && !dom_valid_status(status))) {
        printf("ERR TYPE\n");
        return;
    }
    if (lex_get(parsed, "minhp") != NULL) {
        if (!lex_int(lex_get(parsed, "minhp"), &minhp)) {
            printf("ERR TYPE\n");
            return;
        }
        if (minhp < 0 || minhp > 500) {
            printf("ERR RANGE\n");
            return;
        }
    }
    const Enemy *rows[MAX_ENEMIES];
    int count = 0;
    for (int i = 0; i < reg->enemy_count; ++i) {
        const Enemy *enemy = &reg->enemies[i];
        if (kind != NULL && strcmp(enemy->kind, kind) != 0) {
            continue;
        }
        if (status != NULL && strcmp(enemy->status, status) != 0) {
            continue;
        }
        if (enemy->hp < minhp) {
            continue;
        }
        rows[count++] = enemy;
    }
    qsort(rows, (size_t)count, sizeof(rows[0]), sort_id);
    for (int i = 0; i < count; ++i) {
        printf("ENEMY id=%s type=%s x=%lld y=%lld hp=%lld maxhp=%lld status=%s\n",
               rows[i]->ident, rows[i]->kind, (long long)rows[i]->x, (long long)rows[i]->y,
               (long long)rows[i]->hp, (long long)rows[i]->max_hp, rows[i]->status);
    }
}

void srch_top(const Registry *reg, const ParsedLine *parsed) {
    static const char *required[] = {"mode", "k"};
    const char *bad = lex_require(parsed, required, 2, NULL, 0);
    int64_t k = 0;
    if (bad != NULL) {
        printf("ERR %s\n", bad);
        return;
    }
    if (!lex_int(lex_get(parsed, "k"), &k)) {
        printf("ERR TYPE\n");
        return;
    }
    if (k < 1 || k > 10) {
        printf("ERR RANGE\n");
        return;
    }
    const Enemy *rows[MAX_ENEMIES];
    int count = 0;
    for (int i = 0; i < reg->enemy_count; ++i) {
        if (strcmp(reg->enemies[i].status, "active") == 0) {
            rows[count++] = &reg->enemies[i];
        }
    }
    qsort(rows, (size_t)count, sizeof(rows[0]), sort_top);
    for (int i = 0; i < count && i < k; ++i) {
        printf("TOP rank=%d id=%s type=%s hp=%lld\n", i + 1, rows[i]->ident,
               rows[i]->kind, (long long)rows[i]->hp);
    }
}
