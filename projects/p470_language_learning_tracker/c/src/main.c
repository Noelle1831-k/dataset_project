#include "app.h"

static State state;
static History history;

static int read_number(const char *token, int low, int high, int *value, const char **error) {
    int parsed = 0;
    if (!parse_int(token, &parsed)) {
        *error = "BAD_INT";
        return 0;
    }
    if (!in_range(parsed, low, high)) {
        *error = "RANGE";
        return 0;
    }
    *value = parsed;
    return 1;
}

int main(void) {
    char line[LINE_MAX_LEN];
    char *args[ARG_MAX];
    int argc;
    init_state(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        argc = split_args(line, args, ARG_MAX);
        if (argc == 0) {
            continue;
        }
        if (strcmp(args[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(args[0], "GOAL") == 0) {
            int gid = 0, target = 0;
            const char *first = NULL;
            const char *second = NULL;
            int ok_gid, ok_target;
            const char *failure;
            if (!require_argc(argc, 3)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            ok_gid = read_number(args[1], 1, 1000000, &gid, &first);
            ok_target = read_number(args[2], 1, 100000, &target, &second);
            if (!ok_gid || !ok_target) {
                printf("ERR %s\n", ok_gid ? second : first);
                continue;
            }
            failure = set_goal(&state, &history, gid, target);
            if (failure != NULL) {
                printf("ERR %s\n", failure);
            } else {
                printf("OK GOAL %d %d\n", gid, target);
            }
        } else if (strcmp(args[0], "SESSION") == 0) {
            int sid = 0, gid = 0, minutes = 0, day = 0;
            const char *error = NULL;
            const char *failure;
            int ok;
            if (!require_argc(argc, 5)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            ok = read_number(args[1], 1, 1000000, &sid, &error);
            if (ok) {
                ok = read_number(args[2], 1, 1000000, &gid, &error);
            }
            if (ok) {
                ok = read_number(args[3], 1, 1440, &minutes, &error);
            }
            if (ok) {
                ok = read_number(args[4], 0, 10000, &day, &error);
            }
            if (!ok) {
                printf("ERR %s\n", error);
                continue;
            }
            if (find_goal(&state, gid) == NULL) {
                printf("ERR NO_GOAL\n");
                continue;
            }
            failure = create_session(&state, &history, sid, gid, minutes, day);
            if (failure != NULL) {
                printf("ERR %s\n", failure);
            } else {
                printf("OK SESSION %d %d %d %d\n", sid, gid, minutes, day);
            }
        } else if (strcmp(args[0], "WORD") == 0) {
            int wid = 0, gid = 0, mastery = 0;
            const char *wid_error = NULL;
            const char *mastery_error = NULL;
            const char *gid_error = NULL;
            const char *failure;
            int ok_wid, ok_mastery, ok_gid;
            if (!require_argc(argc, 5) || !valid_term(args[3])) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            ok_wid = read_number(args[1], 1, 1000000, &wid, &wid_error);
            ok_mastery = read_number(args[4], 0, 100, &mastery, &mastery_error);
            ok_gid = read_number(args[2], 1, 1000000, &gid, &gid_error);
            if (!ok_wid || !ok_mastery || !ok_gid) {
                const char *chosen = ok_wid ? (ok_mastery ? gid_error : mastery_error) : wid_error;
                printf("ERR %s\n", chosen);
                continue;
            }
            if (find_goal(&state, gid) == NULL) {
                printf("ERR NO_GOAL\n");
                continue;
            }
            failure = put_word(&state, &history, wid, gid, args[3], mastery);
            if (failure != NULL) {
                printf("ERR %s\n", failure);
            } else {
                printf("OK WORD %d %d %s %d\n", wid, gid, args[3], mastery);
            }
        } else if (strcmp(args[0], "DROP") == 0) {
            int ident = 0;
            const char *error = NULL;
            const char *failure = NULL;
            if (!require_argc(argc, 3) || (strcmp(args[1], "G") != 0 && strcmp(args[1], "S") != 0
                && strcmp(args[1], "W") != 0)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            if (!read_number(args[2], 1, 1000000, &ident, &error)) {
                printf("ERR %s\n", error);
                continue;
            }
            if (strcmp(args[1], "G") == 0) {
                failure = remove_goal(&state, &history, ident);
            } else if (strcmp(args[1], "S") == 0) {
                failure = remove_session(&state, &history, ident);
            } else {
                failure = remove_word(&state, &history, ident);
            }
            if (failure != NULL) {
                printf("ERR %s\n", failure);
            } else {
                printf("OK DROP %s %d\n", args[1], ident);
            }
        } else if (strcmp(args[0], "UNDO") == 0) {
            char action[16];
            if (!require_argc(argc, 1)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            if (undo(&history, &state, action)) {
                printf("OK UNDO %s\n", action);
            } else {
                printf("ERR EMPTY_HISTORY\n");
            }
        } else if (strcmp(args[0], "QUERY") == 0) {
            int gid = 0, low = 0, high = 0;
            const char *gid_error = NULL;
            const char *low_error = NULL;
            const char *high_error = NULL;
            int ok_gid, ok_low, ok_high;
            if (!require_argc(argc, 4)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            ok_gid = read_number(args[1], 1, 1000000, &gid, &gid_error);
            ok_low = read_number(args[2], 0, 10000, &low, &low_error);
            ok_high = read_number(args[3], 0, 10000, &high, &high_error);
            if (!ok_gid || !ok_low || !ok_high) {
                const char *chosen = ok_gid ? (ok_low ? high_error : low_error) : gid_error;
                printf("ERR %s\n", chosen);
                continue;
            }
            if (low > high) {
                printf("ERR RANGE\n");
                continue;
            }
            if (find_goal(&state, gid) == NULL) {
                printf("ERR NO_GOAL\n");
                continue;
            }
            query_goal(&state, gid, low, high);
        } else if (strcmp(args[0], "RANK") == 0) {
            int limit = 0;
            const char *error = NULL;
            int count;
            if (!require_argc(argc, 2)) {
                printf("ERR BAD_ARGS\n");
                continue;
            }
            if (!read_number(args[1], 1, 1000, &limit, &error)) {
                printf("ERR %s\n", error);
                continue;
            }
            count = rank_goals(&state, limit);
            if (count == 0) {
                printf("RANK 0\n");
            }
        } else {
            printf("ERR UNKNOWN\n");
        }
    }
    return 0;
}
