#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static void report_mutation(int code) {
    if (code == RC_DUP) {
        fail("DUP");
    } else if (code == RC_CAPACITY) {
        fail("CAPACITY");
    } else if (code == RC_NOTFOUND) {
        fail("NOTFOUND");
    }
}

static void handle_add(Store *store, History *history, char **args, int argc) {
    if (argc != 5) {
        fail("ARGS");
        return;
    }
    int amount = 0;
    int day = 0;
    char kind[16];
    bool good = valid_id(args[0]) && parse_kind(args[1], kind, sizeof(kind)) &&
        parse_amount(args[2], &amount) && parse_day(args[3], &day) && valid_category(args[4]);
    if (!good) {
        fail("TYPE");
        return;
    }
    Record record;
    int code = add_entry(store, args[0], kind, amount, day, args[4], &record);
    if (code != RC_OK) {
        report_mutation(code);
        return;
    }
    history_push(history, &record);
    printf("OK ADD %s\n", args[0]);
}

static void handle_update(Store *store, History *history, char **args, int argc) {
    if (argc != 4) {
        fail("ARGS");
        return;
    }
    int amount = 0;
    int day = 0;
    bool good = valid_id(args[0]) && parse_amount(args[1], &amount) &&
        parse_day(args[2], &day) && valid_category(args[3]);
    if (!good) {
        fail("TYPE");
        return;
    }
    Record record;
    int code = update_entry(store, args[0], amount, day, args[3], &record);
    if (code != RC_OK) {
        report_mutation(code);
        return;
    }
    history_push(history, &record);
    printf("OK UPDATE %s\n", args[0]);
}

static void handle_delete(Store *store, History *history, char **args, int argc) {
    if (argc != 1) {
        fail("ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        fail("TYPE");
        return;
    }
    Record record;
    int code = delete_entry(store, args[0], &record);
    if (code != RC_OK) {
        report_mutation(code);
        return;
    }
    history_push(history, &record);
    printf("OK DELETE %s\n", args[0]);
}

static void handle_list(Store *store, char **args, int argc) {
    if (argc != 2 && argc != 3) {
        fail("ARGS");
        return;
    }
    int low = 0;
    int high = 0;
    char kind[16] = "";
    bool good = parse_day(args[0], &low) && parse_day(args[1], &high);
    if (argc == 3) {
        good = good && parse_kind(args[2], kind, sizeof(kind));
    }
    if (!good) {
        fail("TYPE");
        return;
    }
    if (low > high) {
        fail("RANGE");
        return;
    }
    int count = 0;
    Entry **found = list_schedule(store, low, high, kind, &count);
    for (int index = 0; index < count; ++index) {
        Entry *entry = found[index];
        printf("ITEM %s %s %d %d %s\n", entry->id, entry->kind, entry->amount, entry->day, entry->category);
    }
    printf("LISTEND %d\n", count);
    free(found);
}

static void handle_rank(Store *store, char **args, int argc) {
    if (argc != 3 && argc != 4) {
        fail("ARGS");
        return;
    }
    int low = 0;
    int high = 0;
    int limit = 0;
    char kind[16] = "";
    bool good = parse_day(args[0], &low) && parse_day(args[1], &high) &&
        parse_uint(args[2], 1, 2000, &limit);
    if (argc == 4) {
        good = good && parse_kind(args[3], kind, sizeof(kind));
    }
    if (!good) {
        fail("TYPE");
        return;
    }
    if (low > high) {
        fail("RANGE");
        return;
    }
    int shown_count = 0;
    int total = 0;
    Entry **shown = rank_schedule(store, low, high, limit, kind, &shown_count, &total);
    for (int index = 0; index < shown_count; ++index) {
        Entry *entry = shown[index];
        printf("RANK %d %s %s %d %d %s\n", index + 1, entry->id, entry->kind, entry->amount, entry->day, entry->category);
    }
    printf("RANKEND %d %d\n", shown_count, total);
    free(shown);
}

static void handle_summary(Store *store, char **args, int argc) {
    if (argc != 2) {
        fail("ARGS");
        return;
    }
    int low = 0;
    int high = 0;
    if (!parse_day(args[0], &low) || !parse_day(args[1], &high)) {
        fail("TYPE");
        return;
    }
    if (low > high) {
        fail("RANGE");
        return;
    }
    char output[512];
    summary_line(store, low, high, output, sizeof(output));
    printf("%s\n", output);
}

static void handle_undo(Store *store, History *history, int argc) {
    if (argc != 0) {
        fail("ARGS");
        return;
    }
    Record record;
    if (!history_pop(history, &record)) {
        printf("UNDO EMPTY\n");
        return;
    }
    apply_inverse(store, &record);
    printf("UNDO OK %s %s\n", op_name(record.op), record.id);
    record_free(&record);
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[1024];
    char command[32];
    char *args[ARG_LIMIT];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int argc = split_line(line, command, args, ARG_LIMIT);
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "ADD") == 0) {
            handle_add(&store, &history, args, argc);
        } else if (strcmp(command, "UPDATE") == 0) {
            handle_update(&store, &history, args, argc);
        } else if (strcmp(command, "DELETE") == 0) {
            handle_delete(&store, &history, args, argc);
        } else if (strcmp(command, "LIST") == 0) {
            handle_list(&store, args, argc);
        } else if (strcmp(command, "RANK") == 0) {
            handle_rank(&store, args, argc);
        } else if (strcmp(command, "SUMMARY") == 0) {
            handle_summary(&store, args, argc);
        } else if (strcmp(command, "UNDO") == 0) {
            handle_undo(&store, &history, argc);
        } else {
            fail("UNKNOWN");
        }
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
