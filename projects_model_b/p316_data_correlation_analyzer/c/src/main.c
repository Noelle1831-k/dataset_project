#include "common.h"

#define STDIN_BUFFER 4096

static StatusCode cli_dispatch(const char *verb, const TokenList *tokens,
                               Registry *reg, Journal *journal, LineBuf *out,
                               CliErr *err)
{
    KvList kv;
    char left[NAME_LEN];
    char right[NAME_LEN];
    CorrResult entry;
    CorrResult ranked[MAX_K];
    int count = 0;
    int index = 0;
    int slot = 0;

    if (strcmp(verb, "REGISTER") == 0) {
        if (lex_decode_kv(tokens, 1, &kv, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        return ops_register(reg, journal, &kv, out, err);
    }
    if (strcmp(verb, "UPDATE") == 0) {
        if (lex_decode_kv(tokens, 1, &kv, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        return ops_update(reg, journal, &kv, out, err);
    }
    if (strcmp(verb, "REMOVE") == 0) {
        if (lex_decode_kv(tokens, 1, &kv, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        return ops_remove(reg, journal, &kv, out, err);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        if (lex_decode_kv(tokens, 1, &kv, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        return ops_rollback(reg, journal, &kv, out, err);
    }
    if (strcmp(verb, "CORRELATE") == 0) {
        if (tokens->count != 3) {
            return err_set(err, "SYNTAX");
        }
        if (lex_parse_var(tokens->items[1], left, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (lex_parse_var(tokens->items[2], right, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (strcmp(left, right) == 0) {
            return err_set(err, "ARG");
        }
        if (srch_correlate(reg, left, right, &entry, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        met_format_correlate(&entry, out);
        return ST_OK;
    }
    if (strcmp(verb, "RANK") == 0) {
        int depth = 3;
        int64_t parsed = 0;
        if (lex_decode_kv(tokens, 1, &kv, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        slot = lex_kv_find(&kv, "k");
        if (slot >= 0) {
            if (lex_parse_bounded(kv.vals[slot], 1, MAX_K, "K_RANGE", &parsed,
                                  err) != ST_OK) {
                return ST_BAD_ARG;
            }
            depth = (int)parsed;
            if (kv.count != 1) {
                return err_set(err, "ARG");
            }
        } else if (kv.count > 0) {
            return err_set(err, "ARG");
        }
        if (srch_rank(reg, depth, ranked, &count, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        lb_addf(out, "OK RANK pairs=%d", count);
        for (index = 0; index < count; index += 1) {
            met_format_pair(index + 1, &ranked[index], out);
        }
        return ST_OK;
    }
    if (strcmp(verb, "REPORT") == 0) {
        int64_t series[MAX_OBS];
        int series_count = 0;
        char name[NAME_LEN];
        Stats stats;
        if (lex_decode_kv(tokens, 1, &kv, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        slot = lex_kv_find(&kv, "var");
        if (kv.count != 1 || slot < 0) {
            return err_set(err, "ARG");
        }
        if (lex_parse_var(kv.vals[slot], name, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        for (index = 0; index < reg->count; index += 1) {
            int cell = 0;
            for (cell = 0; cell < reg->rows[index].count; cell += 1) {
                if (strcmp(reg->rows[index].fields[cell].name, name) == 0) {
                    if (series_count < MAX_OBS) {
                        series[series_count] = reg->rows[index].fields[cell].value;
                        series_count += 1;
                    }
                }
            }
        }
        if (series_count == 0) {
            return err_set(err, "NO_VAR");
        }
        if (met_describe(series, series_count, &stats, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        met_format_report(name, &stats, out);
        return ST_OK;
    }
    return err_set(err, "UNKNOWN");
}

int main(void)
{
    Registry reg;
    Journal journal;
    char buffer[STDIN_BUFFER];
    TokenList tokens;
    LineBuf out;
    CliErr err;

    reg_init(&reg);
    jrn_init(&journal);
    while (fgets(buffer, STDIN_BUFFER, stdin) != NULL) {
        size_t length = strlen(buffer);
        char verb[TOKEN_LEN];
        size_t index = 0;
        int status = 0;

        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        } else if (length == (size_t)STDIN_BUFFER - 1) {
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                continue;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        lex_split(buffer, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        if (tokens.count > MAX_TOKENS) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strlen(tokens.items[0]) >= (size_t)TOKEN_LEN) {
            printf("ERR UNKNOWN\n");
            continue;
        }
        memset(verb, 0, sizeof(verb));
        for (index = 0; index < strlen(tokens.items[0]); index += 1) {
            verb[index] = (char)toupper(tokens.items[0][index]);
        }
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            break;
        }
        lb_reset(&out);
        err.code = "UNKNOWN";
        status = (int)cli_dispatch(verb, &tokens, &reg, &journal, &out, &err);
        if (status != ST_OK) {
            printf("ERR %s\n", err.code);
            continue;
        }
        for (index = 0; index < (size_t)out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    jrn_clear(&journal);
    return 0;
}
