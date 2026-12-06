#include "app.h"

static int handle(const TokenList *tokens, RaceState *state, History *history) {
    const char *command = tokens->items[0];
    if (strcmp(command, "INIT") == 0) {
        if (!parser_require_count(tokens, 2)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        int capacity = 0;
        if (!parser_parse_bounded(tokens->items[1], 1, MAX_CAPACITY, &capacity)) {
            printf("ERR ARG\n");
            return 1;
        }
        store_reset_state(state, capacity);
        history_clear(history);
        printf("OK init %d\n", capacity);
        return 1;
    }
    if (!state->initialized) {
        printf("ERR STATE\n");
        return 1;
    }
    if (strcmp(command, "ADD") == 0) {
        if (!parser_require_count(tokens, 6)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        int rid = 0;
        if (!parser_parse_racer_id(tokens->items[1], &rid)) {
            printf("ERR ARG\n");
            return 1;
        }
        if (!parser_valid_name(tokens->items[2])) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        int speed = 0;
        int handling = 0;
        int stamina = 0;
        if (!parser_parse_bounded(tokens->items[3], 100, 400, &speed) ||
            !parser_parse_bounded(tokens->items[4], 0, 10, &handling) ||
            !parser_parse_bounded(tokens->items[5], 0, 100, &stamina)) {
            printf("ERR ARG\n");
            return 1;
        }
        const char *code = store_can_add(state, rid);
        if (code != NULL) {
            printf("ERR %s\n", code);
            return 1;
        }
        history_record(history, state, "ADD");
        mutations_add_racer(state, rid, tokens->items[2], speed, handling, stamina);
        printf("OK add %d\n", rid);
    } else if (strcmp(command, "DEL") == 0) {
        if (!parser_require_count(tokens, 2)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        int rid = 0;
        if (!parser_parse_racer_id(tokens->items[1], &rid)) {
            printf("ERR ARG\n");
            return 1;
        }
        if (store_find_racer(state, rid) == NULL) {
            printf("ERR NOTFOUND\n");
            return 1;
        }
        history_record(history, state, "DEL");
        mutations_delete_racer(state, rid);
        printf("OK del %d\n", rid);
    } else if (strcmp(command, "STEP") == 0) {
        if (!parser_require_count(tokens, 2)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        int ticks = 0;
        if (!parser_parse_bounded(tokens->items[1], 1, 200, &ticks)) {
            printf("ERR ARG\n");
            return 1;
        }
        history_record(history, state, "STEP");
        mutations_step_race(state, ticks);
        int leader = ranking_leader_id(state);
        int finished = ranking_finished_count(state);
        printf("OK step %d finished=%d leader=", ticks, finished);
        if (leader < 0) {
            printf("-\n");
        } else {
            printf("%d\n", leader);
        }
    } else if (strcmp(command, "QUERY") == 0) {
        if (tokens->count < 2) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        if (strcmp(tokens->items[1], "ALL") == 0) {
            int minimum = 0;
            if (tokens->count == 3) {
                if (!parser_parse_bounded(tokens->items[2], 0, 1000000000, &minimum)) {
                    printf("ERR ARG\n");
                    return 1;
                }
            } else if (tokens->count != 2) {
                printf("ERR SYNTAX\n");
                return 1;
            }
            query_all(state, minimum);
        } else {
            if (!parser_require_count(tokens, 2)) {
                printf("ERR SYNTAX\n");
                return 1;
            }
            int rid = 0;
            if (!parser_parse_racer_id(tokens->items[1], &rid)) {
                printf("ERR ARG\n");
                return 1;
            }
            Racer *racer = query_one(state, rid);
            if (racer == NULL) {
                printf("ERR NOTFOUND\n");
            } else {
                query_print_racer(racer);
            }
        }
    } else if (strcmp(command, "RANK") == 0) {
        if (!parser_require_count(tokens, 2)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        int limit = 0;
        if (!parser_parse_bounded(tokens->items[1], 1, MAX_CAPACITY, &limit)) {
            printf("ERR ARG\n");
            return 1;
        }
        ranking_print(state, limit);
    } else if (strcmp(command, "UNDO") == 0) {
        if (!parser_require_count(tokens, 1)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        char kind[8];
        if (history_is_empty(history)) {
            printf("ERR EMPTY\n");
        } else {
            history_undo(history, state, kind);
            printf("OK undo %s\n", kind);
        }
    } else if (strcmp(command, "STATS") == 0) {
        if (!parser_require_count(tokens, 1)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        analytics_print_stats(state);
    } else if (strcmp(command, "QUIT") == 0) {
        if (!parser_require_count(tokens, 1)) {
            printf("ERR SYNTAX\n");
            return 1;
        }
        return 0;
    } else {
        printf("ERR UNKNOWN\n");
    }
    return 1;
}

int main(void) {
    RaceState state;
    History history;
    char line[1024];
    store_new_state(&state);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        parser_tokenize(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (!handle(&tokens, &state, &history)) {
            break;
        }
    }
    return 0;
}
