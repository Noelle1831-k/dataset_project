#include "app.h"

#include <ctype.h>

static void print_error(int code) {
    printf("ERR %s\n", err_name(code));
}

static void upper_command(const char *token, char *out, size_t size) {
    size_t i = 0;
    for (i = 0; token[i] != '\0' && i + 1 < size; i++) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[i] = ch;
    }
    out[i] = '\0';
}

static void run_hire(State *st, int count, char *tokens[]) {
    char role[WORD_LEN + 1];
    int emp_id = 0;
    int skill = 0;
    int wage = 0;
    int code = ERR_NONE;
    if (!token_count_is(count, 5)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_int_token(tokens[1], 1, 1000000000, &emp_id) ||
        !parse_word_token(tokens[2], role, WORD_LEN) ||
        !parse_int_token(tokens[3], 0, 100, &skill) ||
        !parse_int_token(tokens[4], 1, 10000, &wage)) {
        print_error(ERR_ARG);
        return;
    }
    code = do_hire(st, emp_id, role, skill, wage);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK HIRE %d\n", emp_id);
}

static void run_assign(State *st, int count, char *tokens[]) {
    char task[WORD_LEN + 1];
    int emp_id = 0;
    int priority = 0;
    int effort = 0;
    int code = ERR_NONE;
    if (!token_count_is(count, 5)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_int_token(tokens[1], 1, 1000000000, &emp_id) ||
        !parse_word_token(tokens[2], task, WORD_LEN) ||
        !parse_int_token(tokens[3], 1, 5, &priority) ||
        !parse_int_token(tokens[4], 1, 100, &effort)) {
        print_error(ERR_ARG);
        return;
    }
    code = do_assign(st, emp_id, task, priority, effort);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK ASSIGN %d %s %d %d\n", emp_id, task, priority, effort);
}

static void run_feedback(State *st, int count, char *tokens[]) {
    int emp_id = 0;
    int delta = 0;
    int perf = 0;
    int code = ERR_NONE;
    if (!token_count_is(count, 3)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_int_token(tokens[1], 1, 1000000000, &emp_id) ||
        !parse_int_token(tokens[2], -20, 20, &delta)) {
        print_error(ERR_ARG);
        return;
    }
    code = do_feedback(st, emp_id, delta, &perf);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK FEEDBACK %d %d\n", emp_id, perf);
}

static void run_train(State *st, int count, char *tokens[]) {
    int emp_id = 0;
    int program = 0;
    int skill = 0;
    int code = ERR_NONE;
    if (!token_count_is(count, 3)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_int_token(tokens[1], 1, 1000000000, &emp_id) ||
        !parse_int_token(tokens[2], 1, 3, &program)) {
        print_error(ERR_ARG);
        return;
    }
    code = do_train(st, emp_id, program, &skill);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK TRAIN %d %d %d\n", emp_id, skill, st->budget);
}

static void run_fire(State *st, int count, char *tokens[]) {
    int emp_id = 0;
    int code = ERR_NONE;
    if (!token_count_is(count, 2)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_int_token(tokens[1], 1, 1000000000, &emp_id)) {
        print_error(ERR_ARG);
        return;
    }
    code = do_fire(st, emp_id);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK FIRE %d\n", emp_id);
}

static void run_tick(State *st, int count) {
    int completed = 0;
    int code = ERR_NONE;
    if (!token_count_is(count, 1)) {
        print_error(ERR_ARG);
        return;
    }
    code = do_tick(st, &completed);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    printf("OK TICK %d %d %d\n", st->step, st->budget, completed);
}

static void run_rank(State *st, int count, char *tokens[]) {
    Employee *entries[MAX_EMPLOYEES];
    int scores[MAX_EMPLOYEES];
    int limit = 0;
    int total = 0;
    int i = 0;
    if (!token_count_is(count, 2)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_int_token(tokens[1], 1, 100, &limit)) {
        print_error(ERR_ARG);
        return;
    }
    total = ranked(st, limit, entries, scores);
    printf("OK RANK %d\n", total);
    for (i = 0; i < total; i++) {
        printf("R %d %d %d\n", i + 1, entries[i]->id, scores[i]);
    }
}

static void run_query(State *st, int count, char *tokens[]) {
    Employee *matches[MAX_EMPLOYEES];
    char role[WORD_LEN + 1];
    char line[160];
    int found = 0;
    int i = 0;
    if (!token_count_is(count, 2)) {
        print_error(ERR_ARG);
        return;
    }
    if (!parse_word_token(tokens[1], role, WORD_LEN)) {
        print_error(ERR_ARG);
        return;
    }
    found = query_role(st, role, matches);
    printf("OK QUERY %d\n", found);
    for (i = 0; i < found; i++) {
        format_employee(matches[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void run_list(State *st, int count) {
    Employee *records[MAX_EMPLOYEES];
    char line[160];
    int total = 0;
    int i = 0;
    if (!token_count_is(count, 1)) {
        print_error(ERR_ARG);
        return;
    }
    total = list_records(st, records);
    printf("OK LIST %d\n", total);
    for (i = 0; i < total; i++) {
        format_employee(records[i], line, sizeof(line));
        printf("%s\n", line);
    }
}

static void dispatch(State *st, const char *command, int count, char *tokens[]) {
    if (strcmp(command, "HIRE") == 0) {
        run_hire(st, count, tokens);
    } else if (strcmp(command, "ASSIGN") == 0) {
        run_assign(st, count, tokens);
    } else if (strcmp(command, "FEEDBACK") == 0) {
        run_feedback(st, count, tokens);
    } else if (strcmp(command, "TRAIN") == 0) {
        run_train(st, count, tokens);
    } else if (strcmp(command, "FIRE") == 0) {
        run_fire(st, count, tokens);
    } else if (strcmp(command, "TICK") == 0) {
        run_tick(st, count);
    } else if (strcmp(command, "UNDO") == 0) {
        char label[WORD_LEN + 1];
        if (!token_count_is(count, 1)) {
            print_error(ERR_ARG);
        } else if (!history_undo(st, label)) {
            print_error(ERR_STATE);
        } else {
            printf("OK UNDO %s\n", label);
        }
    } else if (strcmp(command, "LIST") == 0) {
        run_list(st, count);
    } else if (strcmp(command, "QUERY") == 0) {
        run_query(st, count, tokens);
    } else if (strcmp(command, "RANK") == 0) {
        run_rank(st, count, tokens);
    } else if (strcmp(command, "STATS") == 0) {
        char line[160];
        if (!token_count_is(count, 1)) {
            print_error(ERR_ARG);
            return;
        }
        stats_line(st, line, sizeof(line));
        printf("%s\n", line);
    } else {
        print_error(ERR_CMD);
    }
}

static int run_engine(void) {
    static char line[LINE_LIMIT];
    char *tokens[TOKEN_LIMIT + 1];
    State state;
    int has_state = 0;
    memset(&state, 0, sizeof(state));
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char command[32];
        int count = tokenize_line(line, tokens, TOKEN_LIMIT);
        if (count == 0) {
            continue;
        }
        upper_command(tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            if (!token_count_is(count, 1)) {
                print_error(ERR_ARG);
                continue;
            }
            printf("OK QUIT\n");
            return 0;
        }
        if (strcmp(command, "INIT") == 0) {
            int budget = 0;
            int capacity = 0;
            if (!token_count_is(count, 3)) {
                print_error(ERR_ARG);
                continue;
            }
            if (!parse_int_token(tokens[1], 0, 1000000000, &budget) ||
                !parse_int_token(tokens[2], 1, 16, &capacity)) {
                print_error(ERR_ARG);
                continue;
            }
            state_init(&state, budget, capacity);
            has_state = 1;
            printf("OK INIT %d %d\n", budget, capacity);
            continue;
        }
        if (!has_state) {
            print_error(ERR_NOT_INIT);
            continue;
        }
        dispatch(&state, command, count, tokens);
    }
    return 0;
}

int main(void) {
    return run_engine();
}
