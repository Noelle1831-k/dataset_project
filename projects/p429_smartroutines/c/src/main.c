#include "app.h"
#include <ctype.h>

static bool category_known(const char *text) {
    return strcmp(text, "strength") == 0 || strcmp(text, "cardio") == 0 ||
           strcmp(text, "mobility") == 0;
}

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_ex(App *app, char tokens[][MAX_TOKEN], int count) {
    if (count < 2) {
        print_error("SYNTAX");
        return;
    }
    if (strcmp(tokens[1], "ADD") == 0) {
        Exercise values;
        const char *error = parse_exercise(tokens, count, 2, &values);
        if (error != NULL) {
            print_error(error);
            return;
        }
        error = add_exercise(app, &values);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK EX ADD %s\n", values.id);
    } else if (strcmp(tokens[1], "UPD") == 0) {
        if (count != 6 || !valid_id(tokens[2])) {
            print_error("SYNTAX");
            return;
        }
        int minutes = 0;
        int intensity = 0;
        int calories = 0;
        if (!parse_integer(tokens[3], &minutes) || !parse_integer(tokens[4], &intensity) ||
            !parse_integer(tokens[5], &calories)) {
            print_error("BAD_RANGE");
            return;
        }
        if (minutes < 1 || minutes > 240 || intensity < 1 || intensity > 5 ||
            calories < 0 || calories > 5000) {
            print_error("BAD_RANGE");
            return;
        }
        const char *error = update_exercise(app, tokens[2], minutes, intensity, calories);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK EX UPD %s\n", tokens[2]);
    } else if (strcmp(tokens[1], "DEL") == 0) {
        if (count != 3 || !valid_id(tokens[2])) {
            print_error("SYNTAX");
            return;
        }
        const char *error = delete_exercise(app, tokens[2]);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK EX DEL %s\n", tokens[2]);
    } else if (strcmp(tokens[1], "LIST") == 0) {
        if (count > 3) {
            print_error("SYNTAX");
            return;
        }
        bool has_category = count == 3;
        if (has_category && !category_known(tokens[2])) {
            print_error("BAD_CATEGORY");
            return;
        }
        print_exercise_list(app, has_category, has_category ? tokens[2] : "");
    } else {
        print_error("SYNTAX");
    }
}

static void handle_user(App *app, char tokens[][MAX_TOKEN], int count) {
    if (count < 2) {
        print_error("SYNTAX");
        return;
    }
    if (strcmp(tokens[1], "SET") == 0) {
        User values;
        const char *error = parse_profile(tokens, count, 2, &values);
        if (error != NULL) {
            print_error(error);
            return;
        }
        error = set_profile(app, &values);
        if (error != NULL) {
            print_error(error);
            return;
        }
        printf("OK USER SET %s\n", values.id);
    } else if (strcmp(tokens[1], "SHOW") == 0) {
        if (count != 3 || !valid_id(tokens[2])) {
            print_error("SYNTAX");
            return;
        }
        User *user = find_user(app, tokens[2]);
        if (user == NULL) {
            print_error("USER_NOT_FOUND");
            return;
        }
        print_profile(user);
    } else {
        print_error("SYNTAX");
    }
}

static void handle_gen(App *app, char tokens[][MAX_TOKEN], int count) {
    if (count != 3 || !valid_id(tokens[1]) || !valid_id(tokens[2])) {
        print_error("SYNTAX");
        return;
    }
    Plan plan;
    const char *error = generate_plan(app, tokens[1], tokens[2], &plan);
    if (error != NULL) {
        print_error(error);
        return;
    }
    print_plan(&plan);
}

static void handle_log(App *app, char tokens[][MAX_TOKEN], int count) {
    if (count != 4 || !valid_id(tokens[1]) || !valid_id(tokens[2])) {
        print_error("SYNTAX");
        return;
    }
    int minutes = 0;
    if (!parse_integer(tokens[3], &minutes) || minutes < 1 || minutes > 600) {
        print_error("BAD_RANGE");
        return;
    }
    int earned = 0;
    const char *error = log_plan(app, tokens[1], tokens[2], minutes, &earned);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("LOG %s %d %d\n", tokens[2], minutes, earned);
}

static void handle_top(App *app, char tokens[][MAX_TOKEN], int count) {
    if (count < 2 || count > 3) {
        print_error("SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_integer(tokens[1], &limit) || limit < 1 || limit > 50) {
        print_error("BAD_RANGE");
        return;
    }
    bool has_category = count == 3;
    if (has_category && !category_known(tokens[2])) {
        print_error("BAD_CATEGORY");
        return;
    }
    Exercise items[MAX_EXERCISES];
    int found = ranked_exercises(app, limit, has_category, has_category ? tokens[2] : "", items);
    print_top(items, found);
}

static void handle_stats(App *app, char tokens[][MAX_TOKEN], int count) {
    if (count == 1) {
        print_global_stats(app);
        return;
    }
    if (count == 2 && valid_id(tokens[1])) {
        if (!print_user_stats(app, tokens[1])) {
            print_error("USER_NOT_FOUND");
        }
        return;
    }
    print_error("SYNTAX");
}

static void dispatch(App *app, char tokens[][MAX_TOKEN], int count) {
    if (strcmp(tokens[0], "EX") == 0) {
        handle_ex(app, tokens, count);
    } else if (strcmp(tokens[0], "USER") == 0) {
        handle_user(app, tokens, count);
    } else if (strcmp(tokens[0], "GEN") == 0) {
        handle_gen(app, tokens, count);
    } else if (strcmp(tokens[0], "LOG") == 0) {
        handle_log(app, tokens, count);
    } else if (strcmp(tokens[0], "TOP") == 0) {
        handle_top(app, tokens, count);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        handle_stats(app, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            print_error("SYNTAX");
            return;
        }
        char kind[16];
        char id[MAX_ID + 1];
        const char *error = undo_action(app, kind, id);
        if (error != NULL) {
            print_error(error);
        } else {
            printf("OK UNDO %s %s\n", kind, id);
        }
    } else {
        print_error("SYNTAX");
    }
}

int main(void) {
    App app;
    init_app(&app);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[12][MAX_TOKEN];
        int count = split_line(line, tokens, 12);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&app, tokens, count);
    }
    return 0;
}
