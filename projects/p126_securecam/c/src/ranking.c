#include "app.h"

#define SEV_WEIGHT 100
#define TIER_WEIGHT 40
#define ALERT_WEIGHT 25
#define OFFLINE_PENALTY 60

int risk_score(const Camera *cam) {
    int score = cam->sev_sum * SEV_WEIGHT;
    score += (6 - cam->tier) * TIER_WEIGHT;
    score += cam->alerts * ALERT_WEIGHT;
    if (cam->active == 0) {
        score += OFFLINE_PENALTY;
    }
    return score;
}

static int compare_rank(const void *left, const void *right) {
    const Camera *a = (const Camera *)left;
    const Camera *b = (const Camera *)right;
    int score_a = risk_score(a);
    int score_b = risk_score(b);
    if (score_a != score_b) {
        return score_b - score_a;
    }
    if (a->sev_sum != b->sev_sum) {
        return b->sev_sum - a->sev_sum;
    }
    if (a->tier != b->tier) {
        return a->tier - b->tier;
    }
    return strcmp(a->cid, b->cid);
}

void do_rank(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count != 2 && tokens->count != 3) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    Bounded parsed = parse_bounded(tokens->items[1], 0, 1000);
    if (!parsed.ok) {
        result_add(out, "%s", parsed.code);
        return;
    }
    int use_zone = 0;
    const char *zone = NULL;
    if (tokens->count == 3) {
        if (!is_valid_id(tokens->items[2])) {
            result_add(out, "ERR BAD_ID");
            return;
        }
        zone = tokens->items[2];
        use_zone = 1;
    }
    Camera pool[MAX_CAMS];
    int n = 0;
    for (int i = 0; i < state->cam_count; i += 1) {
        if (use_zone && strcmp(state->cams[i].zone, zone) != 0) {
            continue;
        }
        pool[n] = state->cams[i];
        n += 1;
    }
    qsort(pool, (size_t)n, sizeof(Camera), compare_rank);
    int pos = 0;
    int produced = 0;
    while (pos < n && pos < parsed.value) {
        result_add(out, "RANK %d %s %d", pos + 1, pool[pos].cid,
                   risk_score(&pool[pos]));
        pos += 1;
        produced += 1;
    }
    if (produced == 0) {
        result_add(out, "NONE");
    }
}
