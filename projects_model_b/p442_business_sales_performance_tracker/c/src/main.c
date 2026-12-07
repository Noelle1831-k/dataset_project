#include "common.h"

static void set_error(char *out, const char *message) {
    strcpy(out, message);
}

static void handle_command(Tokenized *tokens, Registry *reg, Journal *journal, char *out) {
    char *command = tokens->words[0];
    int count = tokens->count;
    for (; *command != '\0'; command += 1)
        *command = (char)toupper((unsigned char)*command);
    command = tokens->words[0];
    if (strcmp(command, "REGISTER") == 0) {
        char id[ID_CAP], rep[REP_CAP], region[REGION_CAP];
        int64_t amount;
        if (count != 5) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_ident(tokens->words[1], 16, id) != ST_OK ||
            lex_ident(tokens->words[2], 12, rep) != ST_OK ||
            lex_ident(tokens->words[3], 8, region) != ST_OK ||
            lex_integer(tokens->words[4], 0, AMOUNT_MAX, &amount) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        ops_register(reg, journal, id, rep, region, amount, out, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        char id[ID_CAP];
        int64_t amount;
        if (count != 3) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_ident(tokens->words[1], 16, id) != ST_OK ||
            lex_integer(tokens->words[2], 0, AMOUNT_MAX, &amount) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        ops_update(reg, journal, id, amount, out, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "CLOSE") == 0 || strcmp(command, "REMOVE") == 0) {
        char id[ID_CAP];
        if (count != 2) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_ident(tokens->words[1], 16, id) != ST_OK) { set_error(out, "ERR ARG"); return; }
        if (strcmp(command, "CLOSE") == 0) ops_close(reg, journal, id, out, OUTPUT_CAP);
        else ops_remove(reg, journal, id, out, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "GOAL") == 0) {
        char rep[REP_CAP];
        int64_t target;
        if (count != 3) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_ident(tokens->words[1], 12, rep) != ST_OK ||
            lex_integer(tokens->words[2], 1, AMOUNT_MAX, &target) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        ops_goal(reg, journal, rep, target, out, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        char rep[REP_CAP];
        if (count != 2) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_ident(tokens->words[1], 12, rep) != ST_OK) { set_error(out, "ERR ARG"); return; }
        met_report(reg, rep, out, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "FILTER") == 0) {
        const char *allowed[] = {"region", "status", "min", "max"};
        LexOptions options;
        const char *value;
        char region[REGION_CAP] = "ANY", status[WORD_CAP] = "ANY";
        int64_t low = 0, high = AMOUNT_MAX;
        Sale rows[RECORDS_MAX];
        size_t found;
        if (lex_options(tokens, allowed, 4, &options) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        value = lex_option(&options, "region");
        if (value != NULL && lex_ident(value, 8, region) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        value = lex_option(&options, "status");
        if (value != NULL && lex_status(value, status) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        value = lex_option(&options, "min");
        if (value != NULL && lex_integer(value, 0, AMOUNT_MAX, &low) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        value = lex_option(&options, "max");
        if (value != NULL && lex_integer(value, 0, AMOUNT_MAX, &high) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        if (low > high) { set_error(out, "ERR RANGE"); return; }
        found = srch_filter(reg, region, status, low, high, rows, RECORDS_MAX);
        met_render_sales(rows, found, out, OUTPUT_CAP);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        BoardRow rows[RECORDS_MAX];
        char line[512];
        size_t limit_index, found, used = 0;
        int64_t limit_value;
        if (count != 2) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_integer(tokens->words[1], 1, 100, &limit_value) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        found = srch_leaderboard(reg, (size_t)limit_value, rows, RECORDS_MAX);
        if (found == 0) { set_error(out, "NONE count=0"); return; }
        out[0] = '\0';
        for (limit_index = 0; limit_index < found; limit_index += 1) {
            met_board(reg, limit_index + 1, &rows[limit_index], line, sizeof(line));
            if (limit_index != 0) strcat(out, "\n");
            strcat(out, line);
            used += strlen(line);
            if (used >= OUTPUT_CAP - 512) break;
        }
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        int64_t steps;
        size_t remaining = 0;
        if (count != 2) { set_error(out, "ERR SYNTAX"); return; }
        if (lex_integer(tokens->words[1], 1, 1000, &steps) != ST_OK) {
            set_error(out, "ERR ARG"); return;
        }
        if (jrn_rollback(reg, journal, (size_t)steps, &remaining) != ST_OK) {
            set_error(out, "ERR RANGE"); return;
        }
        snprintf(out, OUTPUT_CAP, "OK ROLLBACK n=%" PRId64 " remaining=%zu", steps, remaining);
        return;
    }
    set_error(out, "ERR CMD");
}

int main(void) {
    Registry *reg = (Registry *)malloc(sizeof(Registry));
    Journal *journal = (Journal *)malloc(sizeof(Journal));
    char output[OUTPUT_CAP];
    char raw[1024];
    if (reg == NULL || journal == NULL) return 0;
    reg_init(reg);
    jrn_init(journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Tokenized tokens;
        lex_tokenize(raw, &tokens);
        if (!tokens.valid) { printf("ERR SYNTAX\n"); continue; }
        if (tokens.count == 0) continue;
        for (size_t index = 0; tokens.words[0][index] != '\0'; index += 1)
            tokens.words[0][index] = (char)toupper((unsigned char)tokens.words[0][index]);
        if (strcmp(tokens.words[0], "EXIT") == 0 || strcmp(tokens.words[0], "QUIT") == 0) {
            if (tokens.count == 1) break;
            printf("ERR SYNTAX\n");
            continue;
        }
        handle_command(&tokens, reg, journal, output);
        printf("%s\n", output);
    }
    free(journal);
    free(reg);
    return 0;
}
