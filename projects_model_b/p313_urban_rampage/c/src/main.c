#include "common.h"

static void resolve_leaderboard(Registry *reg, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"k", "min_score", "max_heat"};
    char stray[KEY_MAX + 1];
    IntResult k_res;
    int64_t min_score = 0;
    int64_t max_heat = 99;
    if (!reg_ready(reg)) {
        lb_add(out, "ERR STATE");
        return;
    }
    if (lex_reject_unknown(line, allowed, 3, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    k_res = lex_require_int(line, "k", 1, 32);
    if (!k_res.ok) {
        lb_add(out, "%s", k_res.code);
        return;
    }
    if (lex_has_arg(line, "min_score")) {
        IntResult bound = lex_require_int(line, "min_score", 0, 999999);
        if (!bound.ok) {
            lb_add(out, "%s", bound.code);
            return;
        }
        min_score = bound.value;
    }
    if (lex_has_arg(line, "max_heat")) {
        IntResult bound = lex_require_int(line, "max_heat", 0, 99);
        if (!bound.ok) {
            lb_add(out, "%s", bound.code);
            return;
        }
        max_heat = bound.value;
    }
    srch_render_ranked(reg, k_res.value, min_score, max_heat, out);
}

static void resolve_report(Registry *reg, const ParsedLine *line, LineBuf *out) {
    static const char *const allowed[] = {"id"};
    char stray[KEY_MAX + 1];
    IdResult ident;
    const Vigilante *vig;
    if (!reg_ready(reg)) {
        lb_add(out, "ERR STATE");
        return;
    }
    if (lex_reject_unknown(line, allowed, 1, stray)) {
        lb_add(out, "ERR SYNTAX %s", stray);
        return;
    }
    if (!lex_has_arg(line, "id")) {
        met_render_rollup(reg, out);
        return;
    }
    ident = lex_require_id(line, "id");
    if (!ident.ok) {
        lb_add(out, "%s", ident.code);
        return;
    }
    vig = reg_get_const(reg, ident.value);
    if (vig == NULL) {
        lb_add(out, "ERR NOTFOUND %s", ident.value);
        return;
    }
    met_render_individual(vig, out);
}

static bool dispatch(Engine *eng, const ParsedLine *line, LineBuf *out) {
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        lb_add(out, "BYE vigilantes=%d turn=%lld", reg_count(eng->registry),
               (long long)eng->registry->campaign.turn);
        return true;
    }
    if (strcmp(line->command, "INIT") == 0) {
        ops_handle_init(eng, line, out);
    } else if (strcmp(line->command, "RECRUIT") == 0) {
        ops_handle_recruit(eng, line, out);
    } else if (strcmp(line->command, "DEPLOY") == 0) {
        ops_handle_deploy(eng, line, out);
    } else if (strcmp(line->command, "UPGRADE") == 0) {
        ops_handle_upgrade(eng, line, out);
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        ops_handle_rollback(eng, line, out);
    } else if (strcmp(line->command, "LEADERBOARD") == 0) {
        resolve_leaderboard(eng->registry, line, out);
    } else if (strcmp(line->command, "REPORT") == 0) {
        resolve_report(eng->registry, line, out);
    } else {
        lb_add(out, "ERR UNKNOWN %s", line->command);
    }
    return false;
}

static void run_stream(FILE *input) {
    Registry registry;
    static JournalLog journal;
    Engine eng;
    char raw[512];
    eng.registry = &registry;
    eng.journal = &journal;
    ops_init(&eng);
    while (fgets(raw, (int)sizeof(raw), input) != NULL) {
        ParsedLine line = lex_parse(raw);
        LineBuf out;
        int i;
        lb_reset(&out);
        if (!line.ok) {
            if (line.code[0] != '\0') {
                printf("%s\n", line.code);
            }
            continue;
        }
        if (dispatch(&eng, &line, &out)) {
            for (i = 0; i < out.count; i += 1) {
                printf("%s\n", out.lines[i]);
            }
            return;
        }
        for (i = 0; i < out.count; i += 1) {
            printf("%s\n", out.lines[i]);
        }
    }
}

int main(void) {
    run_stream(stdin);
    return 0;
}
