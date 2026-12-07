#include "common.h"

static int same_ci(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return 0;
        }
        left += 1;
        right += 1;
    }
    return *left == '\0' && *right == '\0';
}

static const char *status_error(StatusCode status) {
    if (status == ST_EXISTS) {
        return "ERR EXISTS";
    }
    if (status == ST_NOT_FOUND) {
        return "ERR NOT_FOUND";
    }
    if (status == ST_BOUNDS) {
        return "ERR BOUNDS";
    }
    return "ERR ARG";
}

static void print_alert(int alert, const char *path) {
    if (alert) {
        printf("ALERT path=%s threshold=1000000\n", path);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    static Entry listing[MAX_ENTRIES];
    char line[512];
    char text[256];
    registry.count = 0;
    journal.count = 0;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[8];
        int count = lex_tokenize(line, tokens, 8);
        if (count == 0) {
            continue;
        }
        int stop = 0;
        if (same_ci(tokens[0], "EXIT") || same_ci(tokens[0], "QUIT")) {
            stop = 1;
        } else if (same_ci(tokens[0], "ADD") && count == 4) {
            int64_t size;
            char kind[8];
            int alert = 0;
            if (!lex_size(tokens[2], &size) || !lex_kind(tokens[3], kind, 8) ||
                !lex_path(tokens[1])) {
                printf("ERR ARG\n");
            } else {
                StatusCode status = ops_add(&registry, &journal, tokens[1], size, kind, &alert);
                if (status == ST_OK) {
                    printf("OK ADD path=%s size=%" PRId64 "\n", tokens[1], size);
                    print_alert(alert, tokens[1]);
                } else {
                    printf("%s\n", status_error(status));
                }
            }
        } else if (same_ci(tokens[0], "UPDATE") && count == 3) {
            int64_t size;
            int alert = 0;
            if (!lex_size(tokens[2], &size) || !lex_path(tokens[1])) {
                printf("ERR ARG\n");
            } else {
                StatusCode status = ops_update(&registry, &journal, tokens[1], size, &alert);
                if (status == ST_OK) {
                    printf("OK UPDATE path=%s size=%" PRId64 "\n", tokens[1], size);
                    print_alert(alert, tokens[1]);
                } else {
                    printf("%s\n", status_error(status));
                }
            }
        } else if (same_ci(tokens[0], "REMOVE") && count == 2) {
            StatusCode status = lex_path(tokens[1]) ? ops_remove(&registry, &journal, tokens[1])
                                                   : ST_BAD_ARG;
            if (status == ST_OK) {
                printf("OK REMOVE path=%s\n", tokens[1]);
            } else {
                printf("%s\n", status_error(status));
            }
        } else if (same_ci(tokens[0], "ROLLBACK") && count == 2) {
            int64_t steps;
            if (!lex_size(tokens[1], &steps)) {
                printf("ERR ARG\n");
            } else {
                int restored = ops_rollback(&registry, &journal, steps);
                if (restored < 0) {
                    printf("ERR EMPTY\n");
                } else {
                    printf("OK ROLLBACK steps=%" PRId64 " restored=%d\n", steps, restored);
                }
            }
        } else if (same_ci(tokens[0], "FILTER") && count == 3) {
            char kind[8];
            int64_t minimum;
            if (!lex_kind(tokens[1], kind, 8) || !lex_size(tokens[2], &minimum)) {
                printf("ERR ARG\n");
            } else {
                int found = srch_filter(&registry, kind, minimum, listing, MAX_ENTRIES);
                printf("OK FILTER count=%d\n", found);
                for (int i = 0; i < found; i += 1) {
                    met_item(&listing[i], text, (int)sizeof(text));
                    printf("%s\n", text);
                }
            }
        } else if (same_ci(tokens[0], "TOP") && count == 2) {
            int64_t limit;
            if (!lex_size(tokens[1], &limit)) {
                printf("ERR ARG\n");
            } else {
                int found = srch_top(&registry, limit, listing, MAX_ENTRIES);
                printf("OK TOP count=%d\n", found);
                for (int i = 0; i < found; i += 1) {
                    met_item(&listing[i], text, (int)sizeof(text));
                    printf("%s\n", text);
                }
            }
        } else if (same_ci(tokens[0], "REPORT") && count == 1) {
            Summary summary;
            met_summary(registry.items, registry.count, &summary);
            met_report(&summary, text, (int)sizeof(text));
            printf("%s\n", text);
        } else {
            printf("ERR SYNTAX\n");
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
