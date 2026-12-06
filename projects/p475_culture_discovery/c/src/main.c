#include "app.h"

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_add(Store *store, History *history,
                       char **parts, int count) {
    IntResult quality;
    IntResult popularity;
    IntResult visits;
    const char *result;
    if (count != 8) {
        emit_error("ARGS");
        return;
    }
    if (!valid_id(parts[1])) {
        emit_error("BAD_ID");
        return;
    }
    if (!valid_title(parts[2])) {
        emit_error("BAD_TITLE");
        return;
    }
    if (!valid_region(parts[3])) {
        emit_error("BAD_REGION");
        return;
    }
    if (!is_kind(parts[4])) {
        emit_error("BAD_KIND");
        return;
    }
    quality = parse_quality(parts[5]);
    if (!quality.ok) {
        emit_error(quality.code);
        return;
    }
    popularity = parse_quality(parts[6]);
    if (!popularity.ok) {
        emit_error(popularity.code);
        return;
    }
    visits = parse_visits(parts[7]);
    if (!visits.ok) {
        emit_error(visits.code);
        return;
    }
    result = add_entry(store, history, parts[1], parts[2], parts[3],
                       parts[4], quality.value, popularity.value, visits.value);
    if (result != NULL) {
        emit_error(result);
        return;
    }
    printf("OK ADD %s\n", parts[1]);
}

static void handle_update(Store *store, History *history,
                          char **parts, int count) {
    const char *result;
    if (count != 4) {
        emit_error("ARGS");
        return;
    }
    if (!valid_id(parts[1])) {
        emit_error("BAD_ID");
        return;
    }
    if (!is_field(parts[2])) {
        emit_error("BAD_FIELD");
        return;
    }
    result = update_entry(store, history, parts[1], parts[2], parts[3]);
    if (result != NULL) {
        emit_error(result);
        return;
    }
    printf("OK UPDATE %s\n", parts[1]);
}

static void handle_delete(Store *store, History *history,
                          char **parts, int count) {
    const char *result;
    if (count != 2) {
        emit_error("ARGS");
        return;
    }
    if (!valid_id(parts[1])) {
        emit_error("BAD_ID");
        return;
    }
    result = delete_entry(store, history, parts[1]);
    if (result != NULL) {
        emit_error(result);
        return;
    }
    printf("OK DELETE %s\n", parts[1]);
}

static void handle_undo(Store *store, History *history,
                        char **parts, int count) {
    Action record;
    (void)parts;
    if (count != 1) {
        emit_error("ARGS");
        return;
    }
    if (!undo_entry(store, history, &record)) {
        emit_error("EMPTY_HISTORY");
        return;
    }
    printf("OK UNDO %s %s\n", record.action, record.id);
}

static void handle_list(Store *store, char **parts, int count) {
    Entry selected[MAX_ENTRIES];
    IntResult minimum;
    IntResult limit;
    int chosen;
    int i = 0;
    char row[256];
    if (count != 5) {
        emit_error("ARGS");
        return;
    }
    if (strcmp(parts[1], "*") != 0 && !valid_region(parts[1])) {
        emit_error("BAD_REGION");
        return;
    }
    if (strcmp(parts[2], "*") != 0 && !is_kind(parts[2])) {
        emit_error("BAD_KIND");
        return;
    }
    minimum = parse_quality(parts[3]);
    if (!minimum.ok) {
        emit_error(minimum.code);
        return;
    }
    limit = parse_count(parts[4], 1000);
    if (!limit.ok) {
        emit_error(limit.code);
        return;
    }
    chosen = select_entries(store, parts[1], parts[2], minimum.value,
                            limit.value, selected, MAX_ENTRIES);
    printf("LIST %d\n", chosen);
    while (i < chosen) {
        listing_row(&selected[i], row, sizeof(row));
        printf("%s\n", row);
        i += 1;
    }
}

static void handle_rank(Store *store, char **parts, int count) {
    Entry selected[MAX_ENTRIES];
    IntResult limit;
    int chosen;
    int i = 0;
    char row[256];
    if (count != 4) {
        emit_error("ARGS");
        return;
    }
    limit = parse_count(parts[1], 1000);
    if (!limit.ok) {
        emit_error(limit.code);
        return;
    }
    if (strcmp(parts[2], "*") != 0 && !valid_region(parts[2])) {
        emit_error("BAD_REGION");
        return;
    }
    if (strcmp(parts[3], "*") != 0 && !is_kind(parts[3])) {
        emit_error("BAD_KIND");
        return;
    }
    chosen = rank_entries(store, limit.value, parts[2], parts[3],
                          selected, MAX_ENTRIES);
    printf("RANK %d\n", chosen);
    while (i < chosen) {
        rank_row(i + 1, &selected[i], row, sizeof(row));
        printf("%s\n", row);
        i += 1;
    }
}

static void handle_stats(Store *store, char **parts, int count) {
    Stats stats;
    char row[256];
    if (count != 3) {
        emit_error("ARGS");
        return;
    }
    if (strcmp(parts[1], "*") != 0 && !valid_region(parts[1])) {
        emit_error("BAD_REGION");
        return;
    }
    if (strcmp(parts[2], "*") != 0 && !is_kind(parts[2])) {
        emit_error("BAD_KIND");
        return;
    }
    stats = compute_stats(store, parts[1], parts[2]);
    stats_line(&stats, row, sizeof(row));
    printf("%s\n", row);
}

static bool dispatch(Store *store, History *history, char *line) {
    char *parts[16];
    int count = tokenize_line(line, parts, 16);
    char *command;
    if (count == 0) {
        return true;
    }
    command = parts[0];
    to_upper(command);
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            emit_error("ARGS");
            return true;
        }
        return false;
    }
    if (strcmp(command, "ADD") == 0) {
        handle_add(store, history, parts, count);
    } else if (strcmp(command, "UPDATE") == 0) {
        handle_update(store, history, parts, count);
    } else if (strcmp(command, "DELETE") == 0) {
        handle_delete(store, history, parts, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, history, parts, count);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(store, parts, count);
    } else if (strcmp(command, "RANK") == 0) {
        handle_rank(store, parts, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(store, parts, count);
    } else {
        emit_error("UNKNOWN_COMMAND");
    }
    return true;
}

int main(void) {
    Store *store = new_store();
    History *history = new_history();
    char line[8192];
    bool running = true;
    if (store == NULL || history == NULL) {
        return 0;
    }
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        running = dispatch(store, history, line);
    }
    free_history(history);
    free_store(store);
    return 0;
}
