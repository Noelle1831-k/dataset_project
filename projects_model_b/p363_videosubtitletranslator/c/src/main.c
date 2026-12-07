#include "common.h"

static const char *const VERBS[] = {
    "CREATE", "TRANSLATE", "REVISE", "LOCK",
    "ROLLBACK", "FILTER", "LEADERBOARD", "REPORT"
};

static bool verb_known(const char *verb)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (strcmp(verb, VERBS[i]) == 0) {
            return true;
        }
    }
    return false;
}

static void trim_line(char *text)
{
    size_t len;
    size_t start = 0;
    while (text[start] && isspace((unsigned char)text[start])) {
        start++;
    }
    len = strlen(text);
    while (len > start && isspace((unsigned char)text[len - 1])) {
        len--;
    }
    if (start > 0) {
        memmove(text, text + start, len - start);
    }
    text[len - start] = '\0';
}

static StatusCode route(OperationEngine *eng, const char *verb,
                        const Line *line, TextBuf *out)
{
    if (strcmp(verb, "CREATE") == 0) return ops_create(eng, line, out);
    if (strcmp(verb, "TRANSLATE") == 0) return ops_translate(eng, line, out);
    if (strcmp(verb, "REVISE") == 0) return ops_revise(eng, line, out);
    if (strcmp(verb, "LOCK") == 0) return ops_lock(eng, line, out);
    if (strcmp(verb, "ROLLBACK") == 0) return ops_rollback(eng, line, out);
    if (strcmp(verb, "FILTER") == 0) return srch_filter(eng->reg, line, out);
    if (strcmp(verb, "LEADERBOARD") == 0) {
        return srch_leaderboard(eng->reg, line, out);
    }
    if (strcmp(verb, "REPORT") == 0) return met_report(eng->reg, line, out);
    return ST_SYNTAX;
}

int main(void)
{
    Registry reg;
    JournalLog journal;
    OperationEngine eng;
    char raw[1024];
    reg_init(&reg);
    jrn_init(&journal);
    eng.reg = &reg;
    eng.jrn = &journal;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        TextBuf out;
        Line line;
        StatusCode st;
        size_t i;
        tb_init(&out);
        trim_line(raw);
        if (raw[0] == '\0') {
            tb_free(&out);
            continue;
        }
        st = lex_parse_line(raw, &line);
        if (st == ST_OK) {
            if (strcmp(line.verb, "EXIT") == 0 ||
                strcmp(line.verb, "QUIT") == 0) {
                tb_free(&out);
                break;
            }
            if (!verb_known(line.verb)) {
                st = ST_SYNTAX;
            } else {
                st = route(&eng, line.verb, &line, &out);
            }
        }
        if (st != ST_OK) {
            printf("ERR %s\n", st_code(st));
        } else {
            for (i = 0; i < out.len; i++) {
                printf("%s\n", out.lines[i]);
            }
        }
        tb_free(&out);
    }
    reg_free(&reg);
    jrn_free(&journal);
    return 0;
}
