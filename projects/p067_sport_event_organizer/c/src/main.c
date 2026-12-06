#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static void upper_word(char *text) {
    for (int index = 0; text[index] != '\0'; index++) {
        if (text[index] >= 'a' && text[index] <= 'z') {
            text[index] = (char)(text[index] - 'a' + 'A');
        }
    }
}

static void handle_add(char *tokens[], int count, Store *state, History *journal) {
    if (count != 6) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    long long date_value = 0;
    long long capacity_value = 0;
    if (!parse_integer(tokens[1], &event_value) ||
        !parse_integer(tokens[3], &date_value) ||
        !parse_integer(tokens[5], &capacity_value)) {
        fail("SYNTAX");
        return;
    }
    if (!valid_word(tokens[2]) || !valid_word(tokens[4])) {
        fail("ARG");
        return;
    }
    if (!in_range(event_value, 1, 999999) || !in_range(date_value, 1, 99991231)) {
        fail("ARG");
        return;
    }
    if (!in_range(capacity_value, 1, 1000)) {
        fail("ARG");
        return;
    }
    int event_id = (int)event_value;
    const char *code = mut_add(state, event_id, tokens[2], (int)date_value,
                               tokens[4], (int)capacity_value);
    if (code[0] != '\0') {
        fail(code);
        return;
    }
    history_record_add(journal, event_id);
    printf("OK\n");
}

static void handle_register(char *tokens[], int count, Store *state, History *journal) {
    if (count != 4) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    long long team_value = 0;
    long long players_value = 0;
    if (!parse_integer(tokens[1], &event_value) ||
        !parse_integer(tokens[2], &team_value) ||
        !parse_integer(tokens[3], &players_value)) {
        fail("SYNTAX");
        return;
    }
    if (!in_range(event_value, 1, 999999) || !in_range(team_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    if (!in_range(players_value, 1, 100)) {
        fail("ARG");
        return;
    }
    int event_id = (int)event_value;
    int team_id = (int)team_value;
    int players = (int)players_value;
    const char *code = mut_register(state, event_id, team_id, players);
    if (code[0] != '\0') {
        fail(code);
        return;
    }
    history_record_register(journal, event_id, team_id, players);
    printf("OK\n");
}

static void handle_assign(char *tokens[], int count, Store *state, History *journal) {
    if (count != 3) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    if (!parse_integer(tokens[1], &event_value)) {
        fail("SYNTAX");
        return;
    }
    if (!valid_word(tokens[2]) || !in_range(event_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    int event_id = (int)event_value;
    const char *code = mut_assign(state, event_id, tokens[2]);
    if (code[0] != '\0') {
        fail(code);
        return;
    }
    history_record_assign(journal, event_id);
    printf("OK\n");
}

static void handle_result(char *tokens[], int count, Store *state, History *journal) {
    if (count != 4) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    long long home_value = 0;
    long long away_value = 0;
    if (!parse_integer(tokens[1], &event_value) ||
        !parse_integer(tokens[2], &home_value) ||
        !parse_integer(tokens[3], &away_value)) {
        fail("SYNTAX");
        return;
    }
    if (!in_range(event_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    if (!in_range(home_value, 0, 1000) || !in_range(away_value, 0, 1000)) {
        fail("ARG");
        return;
    }
    int event_id = (int)event_value;
    const char *code = mut_result(state, event_id, (int)home_value, (int)away_value);
    if (code[0] != '\0') {
        fail(code);
        return;
    }
    history_record_result(journal, event_id);
    printf("OK\n");
}

static void handle_remove(char *tokens[], int count, Store *state, History *journal) {
    if (count != 2) {
        fail("SYNTAX");
        return;
    }
    long long event_value = 0;
    if (!parse_integer(tokens[1], &event_value)) {
        fail("SYNTAX");
        return;
    }
    if (!in_range(event_value, 1, 999999)) {
        fail("ARG");
        return;
    }
    Event snapshot;
    memset(&snapshot, 0, sizeof(snapshot));
    const char *code = mut_remove(state, (int)event_value, &snapshot);
    if (code[0] != '\0') {
        fail(code);
        return;
    }
    history_record_remove(journal, &snapshot);
    printf("OK\n");
}

static void handle_list(char *tokens[], int count, Store *state) {
    if (count != 2 && count != 3) {
        fail("SYNTAX");
        return;
    }
    char *mode = tokens[1];
    upper_word(mode);
    const char *text_argument = NULL;
    int date_argument = 0;
    if (strcmp(mode, "ALL") == 0) {
        if (count != 2) {
            fail("SYNTAX");
            return;
        }
    } else if (strcmp(mode, "SPORT") == 0 || strcmp(mode, "DATE") == 0 ||
               strcmp(mode, "LOC") == 0) {
        if (count != 3) {
            fail("SYNTAX");
            return;
        }
        if (strcmp(mode, "DATE") == 0) {
            long long date_value = 0;
            if (!parse_integer(tokens[2], &date_value)) {
                fail("SYNTAX");
                return;
            }
            if (!in_range(date_value, 1, 99991231)) {
                fail("ARG");
                return;
            }
            date_argument = (int)date_value;
        } else {
            if (!valid_word(tokens[2])) {
                fail("ARG");
                return;
            }
            text_argument = tokens[2];
        }
    } else {
        fail("ARG");
        return;
    }
    int indices[MAX_EVENTS];
    int found = query_filter(state, mode, text_argument, date_argument, indices,
                             MAX_EVENTS);
    rank_indices(state, indices, found);
    printf("LIST count=%d\n", found);
    for (int position = 0; position < found; position++) {
        query_print_event(&state->events[indices[position]]);
    }
}

static void run_command(char *tokens[], int count, Store *state, History *journal) {
    char *command = tokens[0];
    upper_word(command);
    if (strcmp(command, "ADD_EVENT") == 0) {
        handle_add(tokens, count, state, journal);
    } else if (strcmp(command, "REGISTER") == 0) {
        handle_register(tokens, count, state, journal);
    } else if (strcmp(command, "ASSIGN") == 0) {
        handle_assign(tokens, count, state, journal);
    } else if (strcmp(command, "RESULT") == 0) {
        handle_result(tokens, count, state, journal);
    } else if (strcmp(command, "REMOVE") == 0) {
        handle_remove(tokens, count, state, journal);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(tokens, count, state);
    } else if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            fail("SYNTAX");
        } else {
            analytics_print_stats(state);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            fail("SYNTAX");
        } else if (!history_undo(journal, state)) {
            fail("EMPTY");
        } else {
            printf("OK\n");
        }
    } else {
        fail("UNKNOWN");
    }
}

int main(void) {
    static Store state;
    static History journal;
    int initialized = 0;
    char line[2048];
    char *tokens[8];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, 8);
        if (count == 0) {
            continue;
        }
        upper_word(tokens[0]);
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            fail("SYNTAX");
            continue;
        }
        if (strcmp(tokens[0], "INIT") == 0) {
            if (count != 1) {
                fail("SYNTAX");
                continue;
            }
            store_reset(&state);
            history_clear(&journal);
            initialized = 1;
            printf("OK\n");
            continue;
        }
        if (!initialized) {
            fail("INIT");
            continue;
        }
        run_command(tokens, count, &state, &journal);
    }
    return 0;
}
