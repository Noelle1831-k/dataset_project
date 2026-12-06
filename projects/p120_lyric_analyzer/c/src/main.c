#include "app.h"

static void show_report(Store *store, char *args[], int nargs, FILE *stream) {
    Song *song;
    int limit = 0;
    if (nargs != 2) {
        fprintf(stream, "ERR ARGS\n");
        return;
    }
    if (!valid_id(args[0])) {
        fprintf(stream, "ERR ID\n");
        return;
    }
    song = store_find(store, args[0]);
    if (song == NULL) {
        fprintf(stream, "ERR NO_SONG\n");
        return;
    }
    if (!positive_int(args[1], &limit) || limit > 20) {
        fprintf(stream, "ERR RANGE\n");
        return;
    }
    analytics_report(song, limit, stream);
}

static void dispatch(char *line, Store *store, History *history) {
    char *fields[MAX_FIELDS];
    char *saved[MAX_FIELDS];
    int nargs;
    int nfields = split_fields(line, fields, MAX_FIELDS);
    char output[2048];
    if (nfields == 0) {
        return;
    }
    int index;
    for (index = 1; index < nfields; index += 1) {
        saved[index - 1] = fields[index];
    }
    nargs = nfields - 1;
    upper_ascii(fields[0]);
    if (strcmp(fields[0], "CREATE") == 0) {
        mutations_create(store, history, saved, nargs, output, sizeof(output));
    } else if (strcmp(fields[0], "ADD") == 0) {
        mutations_add(store, history, saved, nargs, output, sizeof(output));
    } else if (strcmp(fields[0], "SET") == 0) {
        mutations_set(store, history, saved, nargs, output, sizeof(output));
    } else if (strcmp(fields[0], "DEL") == 0) {
        mutations_del(store, history, saved, nargs, output, sizeof(output));
    } else if (strcmp(fields[0], "UNDO") == 0) {
        if (nargs != 0) {
            snprintf(output, sizeof(output), "ERR ARGS");
        } else {
            history_undo(store, history, output, sizeof(output));
        }
    } else if (strcmp(fields[0], "SHOW") == 0) {
        query_show(store, saved, nargs, stdout);
        return;
    } else if (strcmp(fields[0], "REPORT") == 0) {
        show_report(store, saved, nargs, stdout);
        return;
    } else {
        snprintf(output, sizeof(output), "ERR CMD");
    }
    printf("%s\n", output);
}

int main(void) {
    char line[4096];
    char first[64];
    Store *store = (Store *)calloc(1, sizeof(Store));
    History *history = (History *)calloc(1, sizeof(History));
    if (store == NULL || history == NULL) {
        free(store);
        free(history);
        return 0;
    }
    store_init(store);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (sscanf(line, " %63s", first) != 1) {
            continue;
        }
        upper_ascii(first);
        if (strcmp(first, "QUIT") == 0) {
            break;
        }
        dispatch(line, store, history);
    }
    free(history);
    free(store);
    return 0;
}
