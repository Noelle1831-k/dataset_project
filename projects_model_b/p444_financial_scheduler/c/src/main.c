#include "common.h"

StatusCode handle_line(Registry *registry, Journal *journal, const char *line,
                       LineBuf *out, bool *stop)
{
    Tokens tokens;
    Pairs pairs;
    StatusCode code;
    const char *command;
    char line_out[OUT_LINE_MAX];
    *stop = false;
    out_reset(out);
    if (lex_is_comment(line)) {
        return ST_OK;
    }
    code = lex_tokenize(line, &tokens);
    if (code != ST_OK) {
        out_add(out, "ERR %s", st_code(code));
        return ST_OK;
    }
    command = tokens.items[0];
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    code = lex_collect_pairs(&tokens, 1, &pairs);
    if (code != ST_OK) {
        out_add(out, "ERR %s", st_code(code));
        return ST_OK;
    }
    if (strcmp(command, "REGISTER") == 0) {
        code = ops_register(registry, journal, &pairs, line_out, sizeof(line_out));
        if (code == ST_OK) {
            out_add(out, "%s", line_out);
        }
    } else if (strcmp(command, "UPDATE") == 0) {
        code = ops_update(registry, journal, &pairs, line_out, sizeof(line_out));
        if (code == ST_OK) {
            out_add(out, "%s", line_out);
        }
    } else if (strcmp(command, "REMOVE") == 0) {
        code = ops_remove(registry, journal, &pairs, line_out, sizeof(line_out));
        if (code == ST_OK) {
            out_add(out, "%s", line_out);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        code = ops_rollback(registry, journal, &pairs, line_out, sizeof(line_out));
        if (code == ST_OK) {
            out_add(out, "%s", line_out);
        }
    } else if (strcmp(command, "FILTER") == 0) {
        code = srch_apply_filter(registry, &pairs, out);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        code = srch_leaderboard(registry, &pairs, out);
    } else if (strcmp(command, "REPORT") == 0) {
        int64_t month = 0;
        int64_t horizon = 0;
        int64_t budget = 0;
        code = met_parse_report(&pairs, &month, &horizon, &budget);
        if (code == ST_OK) {
            ReportResult result = met_project(registry, month, horizon, budget);
            met_render_report(&result, out);
        }
    } else {
        code = ST_CMD;
    }
    if (code != ST_OK) {
        out_reset(out);
        out_add(out, "ERR %s", st_code(code));
    }
    return ST_OK;
}

int main(void)
{
    Registry registry;
    Journal journal;
    char line[4096];
    bool stop = false;
    reg_init(&registry);
    jrn_init(&journal);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        LineBuf out;
        int index;
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        handle_line(&registry, &journal, line, &out, &stop);
        for (index = 0; index < out.count; index += 1) {
            printf("%s\n", out.lines[index]);
        }
    }
    jrn_free(&journal);
    return 0;
}
