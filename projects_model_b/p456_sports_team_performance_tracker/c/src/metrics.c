#include "common.h"

static void copy_text(char *target, size_t cap, const char *source) {
    if (cap == 0) {
        return;
    }
    snprintf(target, cap, "%s", source);
}

void out_init(LineList *list) {
    list->count = 0;
}

bool out_push(LineList *list, const char *text) {
    if (list->count >= MAX_OUT_LINES) {
        return false;
    }
    copy_text(list->lines[list->count], OUT_LINE_CAP, text);
    list->count += 1;
    return true;
}

int64_t met_average_possession(const Team *team) {
    return team->matches == 0 ? 0 : team->possession_sum / team->matches;
}

int64_t met_accuracy_bp(const Team *team) {
    return team->shots == 0 ? 0 : team->goals * 10000 / team->shots;
}

static void copy_detail(char *detail, size_t cap, const char *text) {
    snprintf(detail, cap, "%s", text);
}

static int compare_leader(const Team *left, const Team *right, const char **leader) {
    const int64_t left_values[] = {
        left->points, left->goals, met_average_possession(left), met_accuracy_bp(left)
    };
    const int64_t right_values[] = {
        right->points, right->goals, met_average_possession(right), met_accuracy_bp(right)
    };
    for (int index = 0; index < 4; ++index) {
        if (left_values[index] > right_values[index]) {
            *leader = left->name;
            return 0;
        }
        if (left_values[index] < right_values[index]) {
            *leader = right->name;
            return 0;
        }
    }
    *leader = "TIE";
    return 0;
}

StatusCode met_report(const Registry *registry, const Command *command,
                      LineList *list, char *detail, size_t cap) {
    if (lex_arg(command, "team") == NULL) {
        copy_detail(detail, cap, "team");
        return ST_BAD_ARG;
    }
    for (int index = 0; index < command->argc; ++index) {
        const char *key = command->args[index].key;
        if (strcmp(key, "team") != 0 && strcmp(key, "vs") != 0) {
            copy_detail(detail, cap, key);
            return ST_BAD_ARG;
        }
    }
    const char *name = lex_arg(command, "team");
    if (lex_validate_team(name) != ST_OK) {
        copy_detail(detail, cap, "team");
        return ST_BAD_ARG;
    }
    const Team *team = reg_find_const(registry, name);
    if (team == NULL) {
        copy_detail(detail, cap, "team=");
        size_t used = strlen(detail);
        snprintf(detail + used, cap - used, "%s", name);
        return ST_NOT_FOUND;
    }
    out_init(list);
    char line[OUT_LINE_CAP];
    snprintf(line, sizeof(line),
             "REPORT team=%s league=%s matches=%" PRId64 " wins=%" PRId64
             " draws=%" PRId64 " losses=%" PRId64 " goals=%" PRId64
             " assists=%" PRId64 " shots=%" PRId64 " points=%" PRId64
             " poss_avg=%" PRId64 " acc_bp=%" PRId64 " last=%s",
             team->name, team->league, team->matches, team->wins, team->draws,
             team->losses, team->goals, team->assists, team->shots, team->points,
             met_average_possession(team), met_accuracy_bp(team), team->last);
    out_push(list, line);
    const char *other_name = lex_arg(command, "vs");
    if (other_name == NULL) {
        return ST_OK;
    }
    if (lex_validate_team(other_name) != ST_OK) {
        copy_detail(detail, cap, "vs");
        return ST_BAD_ARG;
    }
    const Team *other = reg_find_const(registry, other_name);
    if (other == NULL) {
        copy_detail(detail, cap, "team=");
        size_t used = strlen(detail);
        snprintf(detail + used, cap - used, "%s", other_name);
        return ST_NOT_FOUND;
    }
    const char *leader = "TIE";
    compare_leader(team, other, &leader);
    snprintf(line, sizeof(line),
             "COMPARE team=%s vs=%s points=%" PRId64 ":%" PRId64
             " goals=%" PRId64 ":%" PRId64 " poss_avg=%" PRId64 ":%" PRId64
             " acc_bp=%" PRId64 ":%" PRId64 " leader=%s",
             team->name, other->name, team->points, other->points,
             team->goals, other->goals, met_average_possession(team),
             met_average_possession(other), met_accuracy_bp(team),
             met_accuracy_bp(other), leader);
    out_push(list, line);
    return ST_OK;
}
