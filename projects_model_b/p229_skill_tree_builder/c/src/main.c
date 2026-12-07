#include "common.h"

static void fail(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static bool is_known(const char *command) {
    return strcmp(command, "NODE") == 0 || strcmp(command, "LEARN") == 0 ||
           strcmp(command, "UNLEARN") == 0 || strcmp(command, "ROLLBACK") == 0 ||
           strcmp(command, "QUERY") == 0 || strcmp(command, "REPORT") == 0;
}

static void handle_init(const TokenList *tokens, Engine *engine, Journal *journal) {
    if (tokens->count != 2) {
        fail(ST_SYNTAX);
        return;
    }
    int64_t budget = 0;
    if (lex_parse_i64(tokens->items[1], 0, 1000000, &budget) != ST_OK) {
        fail(ST_RANGE);
        return;
    }
    ops_init(engine, budget);
    jrn_reset(journal, engine);
    printf("OK INIT budget=%" PRId64 "\n", budget);
}

static void handle_node(const TokenList *tokens, Engine *engine, Journal *journal) {
    if (tokens->count != 6) {
        fail(ST_SYNTAX);
        return;
    }
    char id[ID_MAX];
    char prereq[ID_MAX] = "";
    int64_t tier = 0;
    int64_t cost = 0;
    int64_t max_rank = 0;
    StatusCode sid = lex_parse_id(tokens->items[1], id);
    StatusCode stier = lex_parse_i64(tokens->items[2], 1, 5, &tier);
    StatusCode scost = lex_parse_i64(tokens->items[3], 1, 999, &cost);
    StatusCode srank = lex_parse_i64(tokens->items[4], 1, 9, &max_rank);
    StatusCode spreq = ST_OK;
    if (strcmp(tokens->items[5], "NONE") != 0 && strcmp(tokens->items[5], "-") != 0) {
        spreq = lex_parse_id(tokens->items[5], prereq);
    }
    if (sid != ST_OK || spreq != ST_OK) {
        fail(ST_SYNTAX);
        return;
    }
    if (stier != ST_OK || scost != ST_OK || srank != ST_OK) {
        fail(ST_RANGE);
        return;
    }
    StatusCode status = ops_register_node(engine, id, (int)tier, cost, (int)max_rank, prereq);
    if (status != ST_OK) {
        fail(status);
        return;
    }
    jrn_record(journal, engine);
    printf("OK NODE id=%s tier=%" PRId64 " cost=%" PRId64 " max=%" PRId64
           " prereq=%s\n", id, tier, cost, max_rank,
           prereq[0] == '\0' ? "NONE" : prereq);
}

static void handle_rank_change(const TokenList *tokens, Engine *engine,
                               Journal *journal, bool learning) {
    if (tokens->count != 3) {
        fail(ST_SYNTAX);
        return;
    }
    char id[ID_MAX];
    int64_t ranks = 0;
    if (lex_parse_id(tokens->items[1], id) != ST_OK) {
        fail(ST_SYNTAX);
        return;
    }
    if (lex_parse_i64(tokens->items[2], 1, 9, &ranks) != ST_OK) {
        fail(ST_RANGE);
        return;
    }
    StatusCode status = learning ? ops_learn(engine, id, (int)ranks)
                                 : ops_unlearn(engine, id, (int)ranks);
    if (status != ST_OK) {
        fail(status);
        return;
    }
    jrn_record(journal, engine);
    const Node *node = reg_find_const(&engine->reg, id);
    printf("OK %s id=%s ranks=%" PRId64 " total=%d spent=%" PRId64 " left=%" PRId64 "\n",
           learning ? "LEARN" : "UNLEARN", id, ranks, node->ranks,
           reg_total_spent(&engine->reg), ops_remaining(engine));
}

static void handle_filter(const TokenList *tokens, Engine *engine) {
    char tier_raw[ID_MAX];
    char state_raw[ID_MAX];
    int first = lex_decode_pair(tokens->items[2], "tier", tier_raw) &&
                lex_decode_pair(tokens->items[3], "state", state_raw);
    if (!first) {
        int second = lex_decode_pair(tokens->items[3], "tier", tier_raw) &&
                     lex_decode_pair(tokens->items[2], "state", state_raw);
        if (!second) {
            fail(ST_SYNTAX);
            return;
        }
    }
    bool tier_all = strcmp(tier_raw, "all") == 0;
    int64_t tier = 0;
    char state[STATE_MAX];
    if (!tier_all && lex_parse_i64(tier_raw, 1, 5, &tier) != ST_OK) {
        fail(ST_RANGE);
        return;
    }
    if (lex_parse_state(state_raw, state) != ST_OK) {
        fail(ST_SYNTAX);
        return;
    }
    NodeList selected;
    srch_filter(engine, (int)tier, tier_all, state, &selected);
    printf("OK FILTER count=%d tier=%s state=%s\n", selected.count, tier_raw, state);
    for (int i = 0; i < selected.count; i++) {
        const Node *node = &selected.nodes[i];
        printf("ITEM id=%s tier=%d cost=%" PRId64 " max=%d ranks=%d status=%s score=%" PRId64 "\n",
               node->id, node->tier, node->cost, node->max_rank, node->ranks,
               ops_node_status(engine, node), dom_score(node));
    }
}

static void handle_query(const TokenList *tokens, Engine *engine) {
    if (tokens->count == 3 && strcmp(tokens->items[1], "NODE") == 0) {
        char id[ID_MAX];
        if (lex_parse_id(tokens->items[2], id) != ST_OK) {
            fail(ST_SYNTAX);
            return;
        }
        const Node *node = reg_find_const(&engine->reg, id);
        if (node == NULL) {
            fail(ST_NOT_FOUND);
            return;
        }
        char line[OUT_LINE_MAX];
        met_render_node(node, ops_node_status(engine, node),
                        ops_missing_ranks(engine, node), line);
        printf("OK %s\n", line);
        return;
    }
    if (tokens->count == 3 && strcmp(tokens->items[1], "TOP") == 0) {
        int64_t limit = 0;
        if (lex_parse_i64(tokens->items[2], 1, 1000, &limit) != ST_OK) {
            fail(ST_RANGE);
            return;
        }
        NodeList ranked;
        srch_top(engine, limit, &ranked);
        printf("OK TOP count=%d k=%" PRId64 "\n", ranked.count, limit);
        for (int i = 0; i < ranked.count; i++) {
            const Node *node = &ranked.nodes[i];
            printf("RANK pos=%d id=%s score=%" PRId64 " ranks=%d tier=%d cost=%" PRId64 "\n",
                   i + 1, node->id, dom_score(node), node->ranks, node->tier, node->cost);
        }
        return;
    }
    if (tokens->count == 4 && strcmp(tokens->items[1], "FILTER") == 0) {
        handle_filter(tokens, engine);
        return;
    }
    fail(ST_SYNTAX);
}

static void handle_rollback(const TokenList *tokens, Engine *engine, Journal *journal) {
    if (tokens->count != 2) {
        fail(ST_SYNTAX);
        return;
    }
    int64_t steps = 0;
    if (lex_parse_i64(tokens->items[1], 1, 100000, &steps) != ST_OK) {
        fail(ST_RANGE);
        return;
    }
    if (!jrn_has_baseline(journal)) {
        fail(ST_STATE);
        return;
    }
    StatusCode status = jrn_rollback(journal, engine, steps);
    if (status != ST_OK) {
        fail(status);
        return;
    }
    printf("OK ROLLBACK steps=%" PRId64 " nodes=%d spent=%" PRId64 " left=%" PRId64 "\n",
           steps, engine->reg.count, reg_total_spent(&engine->reg), ops_remaining(engine));
}

static bool dispatch(const TokenList *tokens, Engine *engine, Journal *journal) {
    const char *command = tokens->items[0];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            fail(ST_SYNTAX);
            return false;
        }
        return true;
    }
    if (strcmp(command, "INIT") == 0) {
        handle_init(tokens, engine, journal);
        return false;
    }
    if (!is_known(command)) {
        fail(ST_COMMAND);
        return false;
    }
    if (!ops_ready(engine)) {
        fail(ST_STATE);
        return false;
    }
    if (strcmp(command, "NODE") == 0) {
        handle_node(tokens, engine, journal);
    } else if (strcmp(command, "LEARN") == 0) {
        handle_rank_change(tokens, engine, journal, true);
    } else if (strcmp(command, "UNLEARN") == 0) {
        handle_rank_change(tokens, engine, journal, false);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        handle_rollback(tokens, engine, journal);
    } else if (strcmp(command, "QUERY") == 0) {
        handle_query(tokens, engine);
    } else if (tokens->count != 1) {
        fail(ST_SYNTAX);
    } else {
        char line[512];
        ReportValues values;
        met_calculate(engine, &values);
        met_render_report(&values, line);
        printf("OK %s\n", line);
    }
    return false;
}

int main(void) {
    Engine engine;
    Journal journal;
    memset(&engine, 0, sizeof(engine));
    if (!jrn_init(&journal, MAX_HISTORY)) {
        return 1;
    }
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        TokenList tokens;
        lex_split(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (dispatch(&tokens, &engine, &journal)) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
