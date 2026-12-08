#include "common.h"

static const char *const FILE_TOKENS[] = {"file", "tokens"};
static const char *const FILE_ONLY[] = {"file"};
static const char *const MINLEN_ONLY[] = {"minlen"};
static const char *const FILE_MINLEN[] = {"file", "minlen"};
static const char *const TOP_ONLY[] = {"top"};
static const char *const N_KEYS[] = {"n"};
static const char *const NO_KEYS[1] = {NULL};

OpsEngine *ops_create(Registry *reg, Journal *journal) {
    OpsEngine *ops = (OpsEngine *)calloc(1, sizeof(OpsEngine));
    if (ops == NULL) return NULL;
    ops->reg = reg;
    ops->journal = journal;
    ops->scan.items = (DomBlock *)calloc(MAX_BLOCK_RECORDS, sizeof(DomBlock));
    if (ops->scan.items == NULL) {
        free(ops);
        return NULL;
    }
    ops->scan.capacity = MAX_BLOCK_RECORDS;
    ops->scan_min = 0;
    return ops;
}

void ops_destroy(OpsEngine *ops) {
    if (ops == NULL) return;
    free(ops->scan.items);
    free(ops);
}

void ops_invalidate(OpsEngine *ops) {
    srch_reset(&ops->scan);
    ops->scan_min = 0;
}

static int ops_ids(OpsEngine *ops, const TokBuf *tokens, int *ids) {
    bool overflow = false;
    for (int index = 0; index < tokens->count; ++index) {
        const int ident = reg_intern(ops->reg, tokens->items[index]);
        if (ident < 0) overflow = true;
        ids[index] = ident;
    }
    if (overflow) return -1;
    return tokens->count;
}

static StatusCode ops_read(OpsEngine *ops, char **args, int nargs,
                           const char *const *allowed, int nallowed,
                           const char *const *required, int nrequired,
                           PairList *pairs) {
    (void)ops;
    return lex_read_pairs(args, nargs, allowed, nallowed,
                          required, nrequired, pairs);
}

StatusCode ops_register(OpsEngine *ops, char **args, int nargs) {
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, FILE_TOKENS, 2, FILE_TOKENS, 2, &pairs);
    if (st != ST_OK) return st;
    char name[NAME_WIDTH + 1];
    st = lex_parse_name(lex_field(&pairs, "file"), name);
    if (st != ST_OK) return st;
    if (reg_find(ops->reg, name) != NULL) return ST_DUPLICATE;
    if (reg_size(ops->reg) >= MAX_FILES) return ST_RANGE;
    TokBuf tokens;
    st = lex_parse_tokens(lex_field(&pairs, "tokens"), MAX_TOKENS, &tokens);
    if (st != ST_OK) return st;
    int ids[MAX_TOKENS];
    const int ntok = ops_ids(ops, &tokens, ids);
    if (ntok < 0) return ST_RANGE;
    jrn_record(ops->journal, "REGISTER", name, NULL, 0);
    reg_add(ops->reg, name, ids, ntok);
    ops_invalidate(ops);
    printf("OK REGISTER file=%s tokens=%d\n", name, ntok);
    return ST_OK;
}

StatusCode ops_update(OpsEngine *ops, char **args, int nargs) {
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, FILE_TOKENS, 2, FILE_TOKENS, 2, &pairs);
    if (st != ST_OK) return st;
    char name[NAME_WIDTH + 1];
    st = lex_parse_name(lex_field(&pairs, "file"), name);
    if (st != ST_OK) return st;
    DomFile *entry = reg_find(ops->reg, name);
    if (entry == NULL) return ST_NOT_FOUND;
    TokBuf tokens;
    st = lex_parse_tokens(lex_field(&pairs, "tokens"), MAX_TOKENS, &tokens);
    if (st != ST_OK) return st;
    int ids[MAX_TOKENS];
    const int ntok = ops_ids(ops, &tokens, ids);
    if (ntok < 0) return ST_RANGE;
    jrn_record(ops->journal, "UPDATE", name, entry->token_ids, entry->ntok);
    reg_set_tokens(ops->reg, name, ids, ntok);
    ops_invalidate(ops);
    printf("OK UPDATE file=%s tokens=%d\n", name, ntok);
    return ST_OK;
}

StatusCode ops_remove(OpsEngine *ops, char **args, int nargs) {
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, FILE_ONLY, 1, FILE_ONLY, 1, &pairs);
    if (st != ST_OK) return st;
    char name[NAME_WIDTH + 1];
    st = lex_parse_name(lex_field(&pairs, "file"), name);
    if (st != ST_OK) return st;
    DomFile *entry = reg_find(ops->reg, name);
    if (entry == NULL) return ST_NOT_FOUND;
    jrn_record(ops->journal, "REMOVE", name, entry->token_ids, entry->ntok);
    reg_drop(ops->reg, name);
    ops_invalidate(ops);
    printf("OK REMOVE file=%s\n", name);
    return ST_OK;
}

StatusCode ops_scan(OpsEngine *ops, char **args, int nargs) {
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, MINLEN_ONLY, 1, NO_KEYS, 0, &pairs);
    if (st != ST_OK) return st;
    int64_t size = DEFAULT_MIN_BLOCK;
    st = lex_parse_optional(&pairs, "minlen", DEFAULT_MIN_BLOCK,
                            MIN_BLOCK, MAX_MIN_BLOCK, &size);
    if (st != ST_OK) return st;
    const int files = reg_size(ops->reg);
    srch_detect(ops->reg, (int)size, &ops->scan);
    ops->scan_min = (int)size;
    const int pairs_count = files * (files - 1) / 2;
    printf("OK SCAN files=%d pairs=%d blocks=%d truncated=%d\n",
           files, pairs_count, ops->scan.count,
           ops->scan.truncated ? 1 : 0);
    return ST_OK;
}

StatusCode ops_filter(OpsEngine *ops, char **args, int nargs) {
    if (ops->scan_min == 0) return ST_NO_SCAN;
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, FILE_MINLEN, 2, FILE_ONLY, 1, &pairs);
    if (st != ST_OK) return st;
    char name[NAME_WIDTH + 1];
    st = lex_parse_name(lex_field(&pairs, "file"), name);
    if (st != ST_OK) return st;
    if (reg_find(ops->reg, name) == NULL) return ST_NOT_FOUND;
    int64_t size = ops->scan_min;
    st = lex_parse_optional(&pairs, "minlen", ops->scan_min,
                            MIN_BLOCK, MAX_MIN_BLOCK, &size);
    if (st != ST_OK) return st;
    const int cap = ops->scan.count > 0 ? ops->scan.count : 1;
    DomBlock *chosen = (DomBlock *)malloc(sizeof(DomBlock) * (size_t)cap);
    if (chosen == NULL) return ST_EMPTY;
    const int count = srch_filter(&ops->scan, name, (int)size, chosen, cap);
    printf("OK FILTER file=%s minlen=%d blocks=%d\n", name, (int)size, count);
    char rendered[160];
    for (int index = 0; index < count; ++index) {
        dom_render_block(&chosen[index], rendered, sizeof(rendered));
        printf("%s\n", rendered);
    }
    free(chosen);
    return ST_OK;
}

StatusCode ops_report(OpsEngine *ops, char **args, int nargs) {
    if (ops->scan_min == 0) return ST_NO_SCAN;
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, TOP_ONLY, 1, NO_KEYS, 0, &pairs);
    if (st != ST_OK) return st;
    int64_t top = 5;
    st = lex_parse_optional(&pairs, "top", 5, 1, 50, &top);
    if (st != ST_OK) return st;
    const int cap = ops->scan.count > 0 ? ops->scan.count : 1;
    DomBlock *chosen = (DomBlock *)malloc(sizeof(DomBlock) * (size_t)cap);
    if (chosen == NULL) return ST_EMPTY;
    const int count = srch_top(&ops->scan, (int)top, chosen, cap);
    printf("OK REPORT top=%d blocks=%d total=%d\n",
           (int)top, count, ops->scan.count);
    char rendered[160];
    for (int index = 0; index < count; ++index) {
        dom_render_block(&chosen[index], rendered, sizeof(rendered));
        printf("%s\n", rendered);
    }
    free(chosen);
    return ST_OK;
}

StatusCode ops_rollback(OpsEngine *ops, char **args, int nargs) {
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, N_KEYS, 1, N_KEYS, 1, &pairs);
    if (st != ST_OK) return st;
    if (jrn_depth(ops->journal) == 0) return ST_EMPTY;
    int64_t count = 0;
    st = lex_parse_int(lex_field(&pairs, "n"), 1, MAX_HISTORY, &count);
    if (st != ST_OK) return st;
    if ((int)count > jrn_depth(ops->journal)) return ST_RANGE;
    const int remaining = jrn_rollback(ops->journal, (int)count, ops->reg);
    ops_invalidate(ops);
    printf("OK ROLLBACK reverted=%d remaining=%d files=%d\n",
           (int)count, remaining, reg_size(ops->reg));
    return ST_OK;
}

StatusCode ops_metrics(OpsEngine *ops, char **args, int nargs) {
    PairList pairs;
    StatusCode st = ops_read(ops, args, nargs, NO_KEYS, 0, NO_KEYS, 0, &pairs);
    if (st != ST_OK) return st;
    if (ops->scan_min == 0) return ST_NO_SCAN;
    char line[512];
    met_summarize(ops->reg, &ops->scan, line, sizeof(line));
    printf("%s\n", line);
    return ST_OK;
}
