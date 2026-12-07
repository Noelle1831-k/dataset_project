#include "app.h"

bool dispatch(Store *st, char *cmd, char **args, int n, Reject *err) {
    if (strcmp(cmd, "ADD") == 0) {
        return add_media(st, args, n, err);
    }
    if (strcmp(cmd, "UPD") == 0) {
        return update_media(st, args, n, err);
    }
    if (strcmp(cmd, "DEL") == 0) {
        return delete_media(st, args, n, err);
    }
    if (strcmp(cmd, "RENAME") == 0) {
        return apply_rename(st, args, n, err);
    }
    if (strcmp(cmd, "UNDO") == 0) {
        if (n > 1) {
            raise_error(err, "ARG");
            return false;
        }
        long long count = 1;
        if (n == 1) {
            if (!parse_int(args[0], &count)) {
                raise_error(err, "ARG");
                return false;
            }
            if (count < 1 || count > HIST_MAX) {
                raise_error(err, "RANGE");
                return false;
            }
        }
        int left = 0;
        if (!undo_snapshots(st, (int)count, &left, err)) {
            return false;
        }
        printf("OK UNDO %lld %d\n", count, left);
        return true;
    }
    if (strcmp(cmd, "LIST") == 0) {
        return list_files(st, args, n, err);
    }
    if (strcmp(cmd, "RANK") == 0) {
        return rank_list(st, args, n, err);
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (!require_arity(n, 0, err)) {
            return false;
        }
        return stats_line(st, err);
    }
    raise_error(err, "CMD");
    return false;
}

int main(void) {
    Store *store = (Store *)calloc(1, sizeof(Store));
    if (store == NULL) {
        return 1;
    }
    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *args[MAX_TOKENS];
        int n = tokenize(line, args, MAX_TOKENS);
        if (n == 0) {
            continue;
        }
        to_upper(args[0]);
        if (strcmp(args[0], "QUIT") == 0) {
            break;
        }
        bool mutating = strcmp(args[0], "ADD") == 0 || strcmp(args[0], "UPD") == 0 ||
                        strcmp(args[0], "DEL") == 0 || strcmp(args[0], "RENAME") == 0;
        Snap staged;
        if (mutating) {
            capture_snapshot(store, &staged);
        }
        Reject err;
        err.code[0] = '\0';
        if (dispatch(store, args[0], args + 1, n - 1, &err)) {
            if (mutating) {
                commit_snapshot(store, &staged);
            }
        } else {
            printf("ERR %s\n", err.code);
        }
    }
    free(store);
    return 0;
}
