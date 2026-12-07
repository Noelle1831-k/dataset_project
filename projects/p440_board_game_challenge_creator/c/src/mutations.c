#include "app.h"

ErrorCode create_challenge(State *state, const TokenList *tokens, Output *out) {
    ErrorCode code = need_count(tokens, 9);
    if (code != ERR_NONE) {
        return code;
    }
    char cid[ID_MAX];
    code = parse_id(tokens->items[1], cid);
    if (code != ERR_NONE) {
        return code;
    }
    if (tokens->items[2][0] == '\0' || strlen(tokens->items[2]) > 24) {
        return ERR_BAD_ARGS;
    }
    int minp;
    int maxp;
    int difficulty;
    int target;
    int budget;
    code = parse_int(tokens->items[3], 1, 8, &minp);
    if (code != ERR_NONE) {
        return code;
    }
    code = parse_int(tokens->items[4], 1, 8, &maxp);
    if (code != ERR_NONE) {
        return code;
    }
    if (minp > maxp) {
        return ERR_RANGE;
    }
    code = parse_int(tokens->items[5], 1, 5, &difficulty);
    if (code != ERR_NONE) {
        return code;
    }
    if (strcmp(tokens->items[6], "SCORE") != 0 &&
        strcmp(tokens->items[6], "MISSIONS") != 0) {
        return ERR_BAD_MODE;
    }
    code = parse_int(tokens->items[7], 1, 1000000, &target);
    if (code != ERR_NONE) {
        return code;
    }
    code = parse_int(tokens->items[8], 0, 1000000, &budget);
    if (code != ERR_NONE) {
        return code;
    }
    if (find_challenge(state, cid) != NULL) {
        return ERR_DUP_ID;
    }
    Challenge *challenge;
    code = add_challenge(state, cid, &challenge);
    if (code != ERR_NONE) {
        return code;
    }
    snprintf(challenge->name, NAME_MAX, "%s", tokens->items[2]);
    snprintf(challenge->mode, MODE_MAX, "%s", tokens->items[6]);
    challenge->minp = minp;
    challenge->maxp = maxp;
    challenge->difficulty = difficulty;
    challenge->target = target;
    challenge->budget = budget;
    record_action(challenge, ACT_CREATE, NULL, NULL, 0);
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "OK CREATED %s", cid);
    output_add(out, line);
    return ERR_NONE;
}

ErrorCode add_mission_cmd(State *state, const TokenList *tokens, Output *out) {
    ErrorCode code = need_count(tokens, 6);
    if (code != ERR_NONE) {
        return code;
    }
    char cid[ID_MAX];
    char mid[ID_MAX];
    code = parse_id(tokens->items[1], cid);
    if (code != ERR_NONE) {
        return code;
    }
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == NULL) {
        return ERR_UNKNOWN_ID;
    }
    code = parse_id(tokens->items[2], mid);
    if (code != ERR_NONE) {
        return code;
    }
    int points;
    int cost;
    int required;
    code = parse_int(tokens->items[3], 0, 100000, &points);
    if (code != ERR_NONE) {
        return code;
    }
    code = parse_int(tokens->items[4], 0, 100000, &cost);
    if (code != ERR_NONE) {
        return code;
    }
    code = parse_flag(tokens->items[5], &required);
    if (code != ERR_NONE) {
        return code;
    }
    if (find_mission_index(challenge, mid) >= 0) {
        return ERR_DUP_MISSION;
    }
    if (required == 1 && play_count(challenge) > 0) {
        return ERR_LATE_REQUIRED;
    }
    if (!history_available(challenge)) {
        return ERR_CAPACITY;
    }
    code = add_mission(challenge, mid, points, cost, required);
    if (code != ERR_NONE) {
        return code;
    }
    record_action(challenge, ACT_MISSION, mid, NULL, 0);
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "OK MISSION %s %s", cid, mid);
    output_add(out, line);
    return ERR_NONE;
}

ErrorCode set_limit(State *state, const TokenList *tokens, Output *out) {
    ErrorCode code = need_count(tokens, 3);
    if (code != ERR_NONE) {
        return code;
    }
    char cid[ID_MAX];
    code = parse_id(tokens->items[1], cid);
    if (code != ERR_NONE) {
        return code;
    }
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == NULL) {
        return ERR_UNKNOWN_ID;
    }
    int budget;
    code = parse_int(tokens->items[2], 0, 1000000, &budget);
    if (code != ERR_NONE) {
        return code;
    }
    if (!history_available(challenge)) {
        return ERR_CAPACITY;
    }
    int old_budget = challenge->budget;
    challenge->budget = budget;
    record_action(challenge, ACT_LIMIT, NULL, NULL, old_budget);
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "OK LIMIT %s %d", cid, budget);
    output_add(out, line);
    return ERR_NONE;
}

ErrorCode add_play_cmd(State *state, const TokenList *tokens, Output *out) {
    ErrorCode code = need_count(tokens, 6);
    if (code != ERR_NONE) {
        return code;
    }
    char cid[ID_MAX];
    char pid[ID_MAX];
    code = parse_id(tokens->items[1], cid);
    if (code != ERR_NONE) {
        return code;
    }
    Challenge *challenge = find_challenge(state, cid);
    if (challenge == NULL) {
        return ERR_UNKNOWN_ID;
    }
    code = parse_id(tokens->items[2], pid);
    if (code != ERR_NONE) {
        return code;
    }
    int raw;
    int extra;
    code = parse_int(tokens->items[3], 0, 1000000, &raw);
    if (code != ERR_NONE) {
        return code;
    }
    code = parse_int(tokens->items[4], 0, 1000000, &extra);
    if (code != ERR_NONE) {
        return code;
    }
    ClaimList claims;
    code = parse_claims(tokens->items[5], challenge, &claims);
    if (code != ERR_NONE) {
        return code;
    }
    if (find_play_index(challenge, pid) >= 0) {
        return ERR_DUP_PLAYER;
    }
    int claim_indices[MAX_CLAIMS];
    int bonus = 0;
    int mission_cost = 0;
    for (int i = 0; i < claims.count; i += 1) {
        int index = find_mission_index(challenge, claims.items[i]);
        claim_indices[i] = index;
        bonus += challenge->missions[index].points;
        mission_cost += challenge->missions[index].cost;
    }
    int total = raw + bonus;
    int spend = extra + mission_cost;
    int valid = 1;
    if (spend > challenge->budget || total < challenge->target) {
        valid = 0;
    }
    if (strcmp(challenge->mode, "MISSIONS") == 0) {
        for (int i = 0; i < challenge->mission_count; i += 1) {
            if (challenge->missions[i].required == 1) {
                int claimed = 0;
                for (int j = 0; j < claims.count; j += 1) {
                    if (claim_indices[j] == i) {
                        claimed = 1;
                        break;
                    }
                }
                if (!claimed) {
                    valid = 0;
                }
            }
        }
    }
    if (!history_available(challenge)) {
        return ERR_CAPACITY;
    }
    Play play;
    memset(&play, 0, sizeof(Play));
    snprintf(play.pid, ID_MAX, "%s", pid);
    play.raw = raw;
    play.bonus = bonus;
    play.total = total;
    play.extra = extra;
    play.mission_cost = mission_cost;
    play.spend = spend;
    play.valid = valid;
    play.claim_count = claims.count;
    for (int i = 0; i < claims.count; i += 1) {
        play.claims[i] = claim_indices[i];
    }
    code = add_play(challenge, &play);
    if (code != ERR_NONE) {
        return code;
    }
    record_action(challenge, ACT_PLAY, NULL, pid, 0);
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "OK PLAY %s %d %d %d", pid, total, spend, valid);
    output_add(out, line);
    return ERR_NONE;
}
