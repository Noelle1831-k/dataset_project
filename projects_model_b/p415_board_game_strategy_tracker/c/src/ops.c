#include "common.h"

int ops_init(Registry *reg, Journal *log, const Tokens *tokens) {
    char id[24];
    int arch, risk, focus;
    Strategy strategy;
    if (tokens->count != 5) { lex_fail("SYNTAX"); return 0; }
    if (!lex_ident(tokens->words[1], id) || !lex_arch(tokens->words[2], &arch) ||
        !lex_int(tokens->words[3], 0, 100, &risk) || !lex_int(tokens->words[4], 0, 100, &focus)) return 0;
    if (reg_find(reg, id) != NULL) { lex_fail("EXISTS"); return 0; }
    strategy = dom_create(id, arch, risk, focus);
    if (!reg_add(reg, &strategy) || !jrn_reset(log, id, dom_snapshot(&strategy))) return 0;
    printf("OK INIT %s archetype=%s risk=%d focus=%d\n", id, dom_arch_name(arch), risk, focus);
    return 1;
}

int ops_move(Registry *reg, Journal *log, const Tokens *tokens) {
    char id[24];
    int action, tile, value;
    Strategy *strategy;
    if (tokens->count != 5) { lex_fail("SYNTAX"); return 0; }
    if (!lex_ident(tokens->words[1], id) || !lex_action(tokens->words[2], &action) ||
        !lex_int(tokens->words[3], 0, 63, &tile) || !lex_int(tokens->words[4], 0, 50, &value)) return 0;
    strategy = reg_find(reg, id);
    if (strategy == NULL) { lex_fail("NOTFOUND"); return 0; }
    dom_apply(strategy, action, tile, value);
    if (!jrn_record(log, id, dom_snapshot(strategy))) return 0;
    printf("OK MOVE %s turn=%d score=%d risk=%d focus=%d\n", id,
           strategy->moves, strategy->score, strategy->risk, strategy->focus);
    return 1;
}

int ops_undo(Registry *reg, Journal *log, const Tokens *tokens) {
    char id[24];
    int count;
    Strategy *strategy;
    if (tokens->count != 3) { lex_fail("SYNTAX"); return 0; }
    if (!lex_ident(tokens->words[1], id) || !lex_int(tokens->words[2], 1, 10000, &count)) return 0;
    strategy = reg_find(reg, id);
    if (strategy == NULL) { lex_fail("NOTFOUND"); return 0; }
    if (strategy->moves == 0) { lex_fail("EMPTY"); return 0; }
    if (count > strategy->moves) { lex_fail("RANGE"); return 0; }
    dom_restore(strategy, jrn_undo(log, id, count));
    printf("OK UNDO %s removed=%d moves=%d score=%d\n", id, count, strategy->moves, strategy->score);
    return 1;
}

int ops_eval(Registry *reg, const Tokens *tokens) {
    char id[24];
    Strategy *strategy;
    if (tokens->count != 2) { lex_fail("SYNTAX"); return 0; }
    if (!lex_ident(tokens->words[1], id)) return 0;
    strategy = reg_find(reg, id);
    if (strategy == NULL) { lex_fail("NOTFOUND"); return 0; }
    printf("EVAL %s archetype=%s moves=%d score=%d risk=%d focus=%d grade=%s\n",
           id, dom_arch_name(strategy->archetype), strategy->moves, strategy->score,
           strategy->risk, strategy->focus, dom_grade(strategy->score));
    return 1;
}

int ops_filter(Registry *reg, const Tokens *tokens) {
    FilterSpec spec;
    Strategy *out[MAX_STRATS];
    int count, i;
    if (!lex_filter(tokens, 1, &spec)) return 0;
    count = srch_filter(reg, &spec, out);
    printf("FILTER count=%d\n", count);
    for (i = 0; i < count; ++i) {
        printf("ROW id=%s archetype=%s score=%d moves=%d\n", out[i]->id,
               dom_arch_name(out[i]->archetype), out[i]->score, out[i]->moves);
    }
    return 1;
}

int ops_report(Registry *reg, const Tokens *tokens) {
    if (tokens->count != 1) { lex_fail("SYNTAX"); return 0; }
    met_report(reg);
    return 1;
}
