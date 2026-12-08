#include "common.h"

static const char *ops_verdict(int64_t balance) {
    if (balance < BALANCE_LOW) {
        return "REWARD_HEAVY";
    }
    if (balance > BALANCE_HIGH) {
        return "DANGER_HEAVY";
    }
    return "BALANCED";
}

void ops_boot(Engine *engine) {
    reg_init(&engine->reg);
    jrn_init(&engine->jrn);
}

void ops_shutdown(Engine *engine) {
    jrn_free(&engine->jrn);
}

void ops_do_init(Engine *engine, const TokenList *tokens, OutBuf *out) {
    const char *ident = NULL;
    int64_t depth = 0;
    int64_t gold = 0;
    if (tokens->count != 4) {
        ob_line(out, "ERR ARGS");
        return;
    }
    ident = tokens->items[1];
    if (!lex_valid_id(ident)) {
        ob_line(out, "ERR BAD_ID");
        return;
    }
    if (!lex_parse_int(tokens->items[2], &depth) ||
        !lex_parse_int(tokens->items[3], &gold)) {
        ob_line(out, "ERR TYPE");
        return;
    }
    if (!lex_in_range(depth, MIN_DEPTH, MAX_DEPTH)) {
        ob_line(out, "ERR RANGE");
        return;
    }
    if (!lex_in_range(gold, 0, MAX_GOLD)) {
        ob_line(out, "ERR RANGE");
        return;
    }
    if (reg_find(&engine->reg, ident) >= 0) {
        ob_line(out, "ERR EXISTS");
        return;
    }
    if (reg_add(&engine->reg, ident, (int)depth, gold) < 0) {
        ob_line(out, "ERR RANGE");
        return;
    }
    ob_line(out, "OK INIT %s %" PRId64 " %" PRId64, ident, depth, gold);
}

void ops_do_place(Engine *engine, const TokenList *tokens, OutBuf *out) {
    const char *ident = NULL;
    char kind_token[NAME_CAP];
    int64_t room = 0;
    int64_t threat = 0;
    int64_t reward = 0;
    int idx = -1;
    Dungeon *dungeon = NULL;
    Room *cell = NULL;
    if (tokens->count != 6) {
        ob_line(out, "ERR ARGS");
        return;
    }
    ident = tokens->items[1];
    if (!lex_valid_id(ident)) {
        ob_line(out, "ERR BAD_ID");
        return;
    }
    if (!lex_parse_int(tokens->items[2], &room)) {
        ob_line(out, "ERR TYPE");
        return;
    }
    idx = reg_find(&engine->reg, ident);
    if (idx < 0) {
        ob_line(out, "ERR NO_DUNGEON");
        return;
    }
    dungeon = &engine->reg.items[idx];
    lex_upper_copy(tokens->items[3], kind_token, NAME_CAP);
    if (!dom_is_kind(kind_token)) {
        ob_line(out, "ERR BAD_KIND");
        return;
    }
    if (!lex_parse_int(tokens->items[4], &threat) ||
        !lex_parse_int(tokens->items[5], &reward)) {
        ob_line(out, "ERR TYPE");
        return;
    }
    if (!lex_in_range(room, 1, (int64_t)dungeon->depth)) {
        ob_line(out, "ERR BAD_ROOM");
        return;
    }
    if (!lex_in_range(threat, 0, MAX_THREAT)) {
        ob_line(out, "ERR RANGE");
        return;
    }
    if (!lex_in_range(reward, 0, MAX_REWARD)) {
        ob_line(out, "ERR RANGE");
        return;
    }
    jrn_record(&engine->jrn, idx, "PLACE", dungeon);
    cell = &dungeon->rooms[room - 1];
    cell->filled = true;
    cell->kind = dom_kind_of(kind_token);
    cell->threat = threat;
    cell->reward = reward;
    ob_line(out, "OK PLACE %s %" PRId64 " %s %" PRId64 " %" PRId64, ident, room,
            kind_token, threat, reward);
}

void ops_do_delve(Engine *engine, const TokenList *tokens, OutBuf *out) {
    const char *ident = NULL;
    const char *outcome = "CLEAR";
    int64_t power = 0;
    int64_t budget = 0;
    int64_t cleared = 0;
    int64_t loot = 0;
    int64_t score = 0;
    int idx = -1;
    int slot = 0;
    Dungeon *dungeon = NULL;
    Dungeon snap;
    if (tokens->count != 3) {
        ob_line(out, "ERR ARGS");
        return;
    }
    ident = tokens->items[1];
    if (!lex_valid_id(ident)) {
        ob_line(out, "ERR BAD_ID");
        return;
    }
    if (!lex_parse_int(tokens->items[2], &power)) {
        ob_line(out, "ERR TYPE");
        return;
    }
    idx = reg_find(&engine->reg, ident);
    if (idx < 0) {
        ob_line(out, "ERR NO_DUNGEON");
        return;
    }
    if (!lex_in_range(power, 0, MAX_POWER)) {
        ob_line(out, "ERR RANGE");
        return;
    }
    dungeon = &engine->reg.items[idx];
    snap = *dungeon;
    budget = power;
    for (; slot < dungeon->depth; slot += 1) {
        const Room *room = &dungeon->rooms[slot];
        int64_t effort = 0;
        if (!room->filled) {
            continue;
        }
        effort = dom_effective_threat(room);
        if (budget < effort) {
            outcome = "DEFEAT";
            break;
        }
        budget -= effort / 4;
        cleared += 1;
        loot += room->reward;
    }
    if (strcmp(outcome, "DEFEAT") == 0) {
        score = cleared * 100 + loot / 2;
    } else {
        score = cleared * 100 + loot + dungeon->gold / 10;
    }
    jrn_record(&engine->jrn, idx, "DELVE", &snap);
    dungeon->runs += 1;
    dungeon->last_score = score;
    strncpy(dungeon->last_outcome, outcome, (size_t)(OP_CAP - 1));
    dungeon->last_outcome[OP_CAP - 1] = '\0';
    dungeon->total_cleared += cleared;
    ob_line(out, "RUN %s %s %" PRId64 " %" PRId64 " %" PRId64, ident, outcome,
            cleared, loot, score);
}

void ops_do_undo(Engine *engine, const TokenList *tokens, OutBuf *out) {
    const char *ident = NULL;
    int idx = -1;
    JournalEntry entry;
    Dungeon *dungeon = NULL;
    if (tokens->count != 2) {
        ob_line(out, "ERR ARGS");
        return;
    }
    ident = tokens->items[1];
    if (!lex_valid_id(ident)) {
        ob_line(out, "ERR BAD_ID");
        return;
    }
    idx = reg_find(&engine->reg, ident);
    if (idx < 0) {
        ob_line(out, "ERR NO_DUNGEON");
        return;
    }
    if (!jrn_pop(&engine->jrn, idx, &entry)) {
        ob_line(out, "ERR NO_HISTORY");
        return;
    }
    dungeon = &engine->reg.items[idx];
    *dungeon = entry.snap;
    ob_line(out, "UNDO %s %s %" PRId64, ident, entry.op, entry.seq);
}

void ops_do_eval(Engine *engine, const TokenList *tokens, OutBuf *out) {
    const char *ident = NULL;
    int idx = -1;
    int64_t balance = 0;
    int64_t risky = 0;
    Rollup info;
    if (tokens->count != 2) {
        ob_line(out, "ERR ARGS");
        return;
    }
    ident = tokens->items[1];
    if (!lex_valid_id(ident)) {
        ob_line(out, "ERR BAD_ID");
        return;
    }
    idx = reg_find(&engine->reg, ident);
    if (idx < 0) {
        ob_line(out, "ERR NO_DUNGEON");
        return;
    }
    met_rollup(&engine->reg.items[idx], &info);
    balance = met_balance_bp(info.threat_sum, info.reward_sum);
    risky = met_risky(&engine->reg.items[idx], ALERT_THREAT);
    ob_line(out,
            "EVAL %s rooms=%" PRId64 " filled=%" PRId64 " threat_avg=%" PRId64
            " reward_avg=%" PRId64 " balance=%" PRId64 " risky=%" PRId64
            " verdict=%s",
            ident, info.depth, info.filled, info.threat_avg, info.reward_avg, balance,
            risky, ops_verdict(balance));
}

void ops_do_query(Engine *engine, const TokenList *tokens, OutBuf *out) {
    const char *ident = NULL;
    char mode[NAME_CAP];
    int idx = -1;
    const Dungeon *dungeon = NULL;
    RoomRef rows[MAX_ROOMS];
    int total = 0;
    int index = 0;
    if (tokens->count != 3 && tokens->count != 4) {
        ob_line(out, "ERR ARGS");
        return;
    }
    ident = tokens->items[1];
    if (!lex_valid_id(ident)) {
        ob_line(out, "ERR BAD_ID");
        return;
    }
    idx = reg_find(&engine->reg, ident);
    if (idx < 0) {
        ob_line(out, "ERR NO_DUNGEON");
        return;
    }
    dungeon = &engine->reg.items[idx];
    lex_upper_copy(tokens->items[2], mode, NAME_CAP);
    if (strcmp(mode, "TOP") == 0) {
        int64_t limit = 0;
        int64_t rank = 0;
        if (tokens->count != 4) {
            ob_line(out, "ERR ARGS");
            return;
        }
        if (!lex_parse_int(tokens->items[3], &limit)) {
            ob_line(out, "ERR TYPE");
            return;
        }
        if (!lex_in_range(limit, 1, MAX_DEPTH)) {
            ob_line(out, "ERR RANGE");
            return;
        }
        total = srch_top(dungeon, limit, rows, MAX_ROOMS);
        ob_line(out, "TOP %s k=%" PRId64 " shown=%d", ident, limit, total);
        for (; index < total; index += 1) {
            rank += 1;
            ob_line(out, "RANK %" PRId64 " %d %s %" PRId64 " %" PRId64, rank,
                    rows[index].slot, dom_kind_name(rows[index].room->kind),
                    rows[index].room->threat, rows[index].room->reward);
        }
        return;
    }
    if (tokens->count != 3) {
        ob_line(out, "ERR ARGS");
        return;
    }
    if (strcmp(mode, "STATE") == 0) {
        char line[LINE_CAP];
        met_fmt_state(dungeon, line, sizeof(line));
        ob_line(out, "%s", line);
        return;
    }
    if (strcmp(mode, "ROOMS") == 0) {
        total = srch_room_scan(dungeon, rows, MAX_ROOMS);
        for (; index < total; index += 1) {
            if (!rows[index].room->filled) {
                ob_line(out, "ROOM %d EMPTY", rows[index].slot);
            } else {
                ob_line(out, "ROOM %d %s %" PRId64 " %" PRId64, rows[index].slot,
                        dom_kind_name(rows[index].room->kind), rows[index].room->threat,
                        rows[index].room->reward);
            }
        }
        return;
    }
    if (strcmp(mode, "JOURNAL") == 0) {
        int size = jrn_size(&engine->jrn, idx);
        ob_line(out, "JOURNAL %s entries=%d", ident, size);
        for (; index < size; index += 1) {
            const JournalEntry *entry = jrn_at(&engine->jrn, idx, index);
            if (entry != NULL) {
                ob_line(out, "ENTRY %" PRId64 " %s", entry->seq, entry->op);
            }
        }
        return;
    }
    ob_line(out, "ERR BAD_QUERY");
}

void ops_do_stats(Engine *engine, const TokenList *tokens, OutBuf *out) {
    int64_t scores[MAX_ENTITIES];
    int idxs[MAX_ENTITIES];
    int count = 0;
    int index = 0;
    int best = -1;
    const char *best_ident = "-";
    int64_t best_score = 0;
    char line[LINE_CAP];
    if (tokens->count != 1) {
        ob_line(out, "ERR ARGS");
        return;
    }
    count = reg_scored(&engine->reg, idxs, MAX_ENTITIES);
    for (; index < count; index += 1) {
        scores[index] = engine->reg.items[idxs[index]].last_score;
    }
    best = reg_leader(&engine->reg);
    if (best >= 0) {
        best_ident = engine->reg.items[best].ident;
        best_score = engine->reg.items[best].last_score;
    }
    met_fmt_stats(reg_count(&engine->reg), reg_sum_runs(&engine->reg),
                  reg_sum_cleared(&engine->reg), best_ident, best_score,
                  met_mean(scores, count), met_median(scores, count), line,
                  sizeof(line));
    ob_line(out, "%s", line);
}
