#include "app.h"

static void print_error(const ParseResult *result) {
    printf("%s\n", result->err);
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[TOKEN_MAX];
        int count = split_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        char out[OUT_MAX];
        if (strcmp(tokens[0], "ADD") == 0) {
            if (count != 6) {
                printf("ERR SYNTAX\n");
                continue;
            }
            ParseResult iid = parse_id(tokens[1]);
            if (!iid.ok) {
                print_error(&iid);
                continue;
            }
            ParseResult sev = parse_sev(tokens[2]);
            if (!sev.ok) {
                print_error(&sev);
                continue;
            }
            ParseResult risk = parse_risk(tokens[3]);
            if (!risk.ok) {
                print_error(&risk);
                continue;
            }
            ParseResult asset = parse_asset(tokens[4]);
            if (!asset.ok) {
                print_error(&asset);
                continue;
            }
            ParseResult state = parse_state(tokens[5]);
            if (!state.ok) {
                print_error(&state);
                continue;
            }
            do_add(&store, &history, iid.value, sev.value, risk.value,
                   asset.text, state.text, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            if (count != 5) {
                printf("ERR SYNTAX\n");
                continue;
            }
            ParseResult iid = parse_id(tokens[1]);
            if (!iid.ok) {
                print_error(&iid);
                continue;
            }
            ParseResult sev = parse_sev(tokens[2]);
            if (!sev.ok) {
                print_error(&sev);
                continue;
            }
            ParseResult risk = parse_risk(tokens[3]);
            if (!risk.ok) {
                print_error(&risk);
                continue;
            }
            ParseResult state = parse_state(tokens[4]);
            if (!state.ok) {
                print_error(&state);
                continue;
            }
            do_update(&store, &history, iid.value, sev.value, risk.value,
                      state.text, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "DEL") == 0) {
            if (count != 2) {
                printf("ERR SYNTAX\n");
                continue;
            }
            ParseResult iid = parse_id(tokens[1]);
            if (!iid.ok) {
                print_error(&iid);
                continue;
            }
            do_delete(&store, &history, iid.value, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(tokens[0], "QUERY") == 0) {
            if (count != 3) {
                printf("ERR SYNTAX\n");
                continue;
            }
            ParseResult state = parse_filter_state(tokens[1]);
            if (!state.ok) {
                print_error(&state);
                continue;
            }
            ParseResult low = parse_risk(tokens[2]);
            if (!low.ok) {
                print_error(&low);
                continue;
            }
            cmd_query(&store, state.text, low.value);
        } else if (strcmp(tokens[0], "SCAN") == 0) {
            if (count != 3) {
                printf("ERR SYNTAX\n");
                continue;
            }
            ParseResult asset = parse_asset(tokens[1]);
            if (!asset.ok) {
                print_error(&asset);
                continue;
            }
            ParseResult low = parse_risk(tokens[2]);
            if (!low.ok) {
                print_error(&low);
                continue;
            }
            cmd_scan(&store, asset.text, low.value);
        } else if (strcmp(tokens[0], "TOP") == 0) {
            if (count != 2) {
                printf("ERR SYNTAX\n");
                continue;
            }
            long long k = 0;
            if (!parse_signed_int(tokens[1], &k)) {
                printf("ERR ARG\n");
                continue;
            }
            if (k < 0 || k > 1000000) {
                printf("ERR RANGE\n");
                continue;
            }
            cmd_top(&store, (int)k);
        } else if (strcmp(tokens[0], "STATS") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            cmd_stats(&store);
        } else if (strcmp(tokens[0], "ALERTS") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            cmd_alerts(&store);
        } else if (strcmp(tokens[0], "UNDO") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            history_undo(&history, &store, out, sizeof(out));
            printf("%s\n", out);
        } else {
            printf("ERR SYNTAX\n");
        }
    }
    return 0;
}
