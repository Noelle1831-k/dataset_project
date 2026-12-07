#include "app.h"

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void discard_history(History *history, Catalog *catalog) {
    history_undo(history, catalog);
}

static void run_line(const char *command, char **args, int argc, App *app) {
    if (strcmp(command, "SET") == 0) {
        if (argc != 3) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        long long date = 0;
        if (!parse_integer(args[1], &date)) {
            emit_error("NUM");
            return;
        }
        const char *boundary_error = check_range(date, 1, DATE_MAX);
        if (boundary_error != NULL) {
            emit_error(boundary_error);
            return;
        }
        if (!valid_title(args[2])) {
            emit_error("WORD");
            return;
        }
        history_record(&app->history, &app->catalog);
        MutationResult result;
        set_meeting(&app->catalog, args[0], (int)date, args[2], &result);
        if (result.err[0] != '\0') {
            discard_history(&app->history, &app->catalog);
            emit_error(result.err);
        } else if (result.created) {
            printf("OK SET %s CREATE\n", args[0]);
        } else {
            printf("OK SET %s UPDATE\n", args[0]);
        }
        return;
    }
    if (strcmp(command, "JOIN") == 0) {
        if (argc != 4) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        if (!valid_word(args[1]) || !valid_word(args[2])) {
            emit_error("WORD");
            return;
        }
        long long weight = 0;
        if (!parse_integer(args[3], &weight)) {
            emit_error("NUM");
            return;
        }
        const char *boundary_error = check_range(weight, 1, 9);
        if (boundary_error != NULL) {
            emit_error(boundary_error);
            return;
        }
        history_record(&app->history, &app->catalog);
        MutationResult result;
        join_meeting(&app->catalog, args[0], args[1], args[2], (int)weight, &result);
        if (result.err[0] != '\0') {
            discard_history(&app->history, &app->catalog);
            emit_error(result.err);
        } else {
            printf("OK JOIN %s %s %d\n", args[0], args[1], result.count);
        }
        return;
    }
    if (strcmp(command, "NOTE") == 0) {
        if (argc != 4) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        if (!valid_word(args[1])) {
            emit_error("WORD");
            return;
        }
        long long minutes = 0;
        long long duration = 0;
        int minutes_ok = parse_integer(args[2], &minutes);
        int duration_ok = parse_integer(args[3], &duration);
        if (!minutes_ok) {
            emit_error("NUM");
            return;
        }
        const char *first_error = check_range(minutes, 1, 600);
        if (first_error != NULL) {
            emit_error(first_error);
            return;
        }
        if (!duration_ok) {
            emit_error("NUM");
            return;
        }
        const char *second_error = check_range(duration, 1, 600);
        if (second_error != NULL) {
            emit_error(second_error);
            return;
        }
        history_record(&app->history, &app->catalog);
        MutationResult result;
        add_note(&app->catalog, args[0], args[1], (int)minutes, (int)duration, &result);
        if (result.err[0] != '\0') {
            discard_history(&app->history, &app->catalog);
            emit_error(result.err);
        } else {
            printf("OK NOTE %s %s %d\n", args[0], args[1], result.count);
        }
        return;
    }
    if (strcmp(command, "CLOSE") == 0) {
        if (argc != 1) {
            emit_error("ARGS");
            return;
        }
        if (!valid_id(args[0])) {
            emit_error("ID");
            return;
        }
        history_record(&app->history, &app->catalog);
        MutationResult result;
        close_meeting(&app->catalog, args[0], &result);
        if (result.err[0] != '\0') {
            discard_history(&app->history, &app->catalog);
            emit_error(result.err);
        } else {
            printf("OK CLOSE %s %lld\n", args[0], result.score);
        }
        return;
    }
    if (strcmp(command, "LIST") == 0) {
        if (argc != 1) {
            emit_error("ARGS");
            return;
        }
        if (!valid_scope(args[0])) {
            emit_error("SCOPE");
            return;
        }
        MeetingRow rows[MAX_MEETINGS];
        int count = list_meetings(&app->catalog, args[0], rows, MAX_MEETINGS);
        if (count == 0) {
            printf("EMPTY\n");
        }
        for (int index = 0; index < count; index += 1) {
            MeetingRow *row = &rows[index];
            printf("MEETING %s %d %s %d %d %lld\n", row->id, row->date, row->status, row->attendees, row->notes, row->score);
        }
        return;
    }
    if (strcmp(command, "TOP") == 0) {
        if (argc != 1) {
            emit_error("ARGS");
            return;
        }
        long long limit = 0;
        if (!parse_integer(args[0], &limit)) {
            emit_error("NUM");
            return;
        }
        const char *boundary_error = check_range(limit, 1, 64);
        if (boundary_error != NULL) {
            emit_error(boundary_error);
            return;
        }
        RankRow rows[MAX_MEETINGS];
        int count = top_meetings(&app->catalog, (int)limit, rows, MAX_MEETINGS);
        if (count == 0) {
            printf("EMPTY\n");
        }
        for (int index = 0; index < count; index += 1) {
            printf("RANK %d %s %lld\n", index + 1, rows[index].id, rows[index].score);
        }
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        if (argc != 2) {
            emit_error("ARGS");
            return;
        }
        long long date_from = 0;
        long long date_to = 0;
        int from_ok = parse_integer(args[0], &date_from);
        int to_ok = parse_integer(args[1], &date_to);
        if (!from_ok) {
            emit_error("NUM");
            return;
        }
        const char *first_error = check_range(date_from, 1, DATE_MAX);
        if (first_error != NULL) {
            emit_error(first_error);
            return;
        }
        if (!to_ok) {
            emit_error("NUM");
            return;
        }
        const char *second_error = check_range(date_to, 1, DATE_MAX);
        if (second_error != NULL) {
            emit_error(second_error);
            return;
        }
        if (date_from > date_to) {
            emit_error("RANGE");
            return;
        }
        Stats stats = compute_stats(&app->catalog, (int)date_from, (int)date_to);
        printf("STATS %d %d %d %d %d %lld\n", stats.count, stats.closed, stats.attendees, stats.notes, stats.minutes, stats.mean_score);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (argc != 0) {
            emit_error("ARGS");
            return;
        }
        if (!history_undo(&app->history, &app->catalog)) {
            emit_error("EMPTY_HISTORY");
        } else {
            printf("OK UNDO\n");
        }
        return;
    }
    emit_error("UNKNOWN");
}

int main(void) {
    static App app;
    catalog_init(&app.catalog);
    history_init(&app.history);
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count != 1) {
                emit_error("ARGS");
                continue;
            }
            break;
        }
        run_line(tokens[0], &tokens[1], count - 1, &app);
    }
    return 0;
}
