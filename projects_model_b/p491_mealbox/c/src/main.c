#include "common.h"

static void dispatch(const TokenList *tokens, Registry *registry, JournalLog *journal, CommandResult *result) {
    met_init_result(result);
    if (tokens->count == 0) {
        met_error_result(result, ST_SYNTAX);
        return;
    }
    const char *command = tokens->tok[0];
    char uid[CODE_LEN];
    char item_id[CODE_LEN];
    char restaurant[CODE_LEN];
    int64_t number = 0;
    int64_t qty = 0;
    Plan plan = PLAN_BASIC;
    StatusCode status = ST_OK;

    if (strcmp(command, "REGISTER") == 0) {
        status = lex_expect(tokens, 4);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[1], uid);
        if (status == ST_OK) status = lex_parse_plan(tokens->tok[2], &plan);
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[3], 10000, 99999, &number);
        if (status == ST_OK) {
            ops_register(registry, uid, plan, number, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    if (strcmp(command, "CATALOG") == 0) {
        status = lex_expect(tokens, 6);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[1], item_id);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[2], restaurant);
        int64_t price = 0;
        int64_t prep = 0;
        int64_t slots = 0;
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[3], 100, 10000, &price);
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[4], 5, 120, &prep);
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[5], 1, 127, &slots);
        if (status == ST_OK) {
            ops_catalog(registry, item_id, restaurant, price, prep, slots, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    if (strcmp(command, "SELECT") == 0) {
        status = lex_expect(tokens, 4);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[1], uid);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[2], item_id);
        if (status == ST_OK) status = lex_parse_qty(tokens->tok[3], &qty);
        if (status == ST_OK) {
            ops_select(registry, journal, uid, item_id, qty, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    if (strcmp(command, "CANCEL") == 0) {
        status = lex_expect(tokens, 3);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[1], uid);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[2], item_id);
        if (status == ST_OK) {
            ops_cancel(registry, journal, uid, item_id, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    if (strcmp(command, "SCHEDULE") == 0) {
        status = lex_expect(tokens, 4);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[1], uid);
        int64_t day = 0;
        int64_t window = 0;
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[2], 0, 6, &day);
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[3], 0, 3, &window);
        if (status == ST_OK) {
            ops_schedule(registry, journal, uid, day, window, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        status = lex_expect(tokens, 2);
        if (status == ST_OK) status = lex_parse_i64(tokens->tok[1], 1, 5, &number);
        if (status == ST_OK) {
            srch_leaderboard(registry, number, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        status = lex_expect(tokens, 2);
        if (status == ST_OK) status = lex_parse_code(tokens->tok[1], uid);
        if (status == ST_OK) {
            ops_rollback(registry, journal, uid, result);
        } else {
            met_error_result(result, status);
        }
        return;
    }
    met_error_result(result, ST_SYNTAX);
}

int main(void) {
    Registry registry;
    JournalLog journal;
    reg_init(&registry);
    jrn_init(&journal);
    char raw[512];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        raw[strcspn(raw, "\r\n")] = '\0';
        size_t start = 0;
        size_t length = strlen(raw);
        while (start < length && isspace((unsigned char)raw[start]) != 0) {
            start++;
        }
        while (length > start && isspace((unsigned char)raw[length - 1]) != 0) {
            length--;
        }
        if (start == length) {
            continue;
        }
        char line[512];
        size_t line_length = length - start;
        memcpy(line, raw + start, line_length);
        line[line_length] = '\0';
        if (line_length > 256) {
            printf("ERR SYNTAX\n");
            continue;
        }
        TokenList tokens;
        StatusCode status = lex_tokenize(line, &tokens);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_text(status));
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        if (strcmp(tokens.tok[0], "EXIT") == 0 || strcmp(tokens.tok[0], "QUIT") == 0) {
            break;
        }
        CommandResult result;
        dispatch(&tokens, &registry, &journal, &result);
        if (result.status != ST_OK) {
            printf("ERR %s\n", dom_status_text(result.status));
        } else {
            for (int index = 0; index < result.line_count; index++) {
                printf("%s\n", result.lines[index]);
            }
        }
    }
    return 0;
}
