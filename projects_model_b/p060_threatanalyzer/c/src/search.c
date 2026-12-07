#include "common.h"

typedef struct {
    char key[12];
    char value[16];
    int op;
    int64_t number;
} Pred;

typedef struct {
    Pred preds[PRED_MAX];
    int count;
    char sort[12];
    int desc;
    int64_t limit;
} FilterSpec;

static bool numeric_key(const char *key) {
    return strcmp(key, "severity") == 0 || strcmp(key, "confidence") == 0;
}

static bool text_value(const char *key, const char *value) {
    if (strcmp(key, "status") == 0) return strcmp(value, "open") == 0 || strcmp(value, "triage") == 0 || strcmp(value, "closed") == 0;
    if (strcmp(key, "source") == 0) return strcmp(value, "net") == 0 || strcmp(value, "log") == 0 || strcmp(value, "user") == 0 || strcmp(value, "host") == 0;
    return strcmp(value, "malware") == 0 || strcmp(value, "phish") == 0 || strcmp(value, "intrusion") == 0 ||
           strcmp(value, "anomaly") == 0 || strcmp(value, "exfil") == 0;
}

static StatusCode parse_filter(char **tokens, int count, FilterSpec *spec) {
    spec->count = 0;
    spec->desc = 0;
    spec->limit = -1;
    strcpy(spec->sort, "id");
    for (int index = 0; index < count; index++) {
        char *key = NULL, *value = NULL;
        int op = CMP_EQ;
        if (lex_comparison(tokens[index], &key, &op, &value) != ST_OK) return ST_SYNTAX;
        if (strcmp(key, "sort") == 0 || strcmp(key, "order") == 0 || strcmp(key, "limit") == 0) {
            if (op != CMP_EQ) return ST_SYNTAX;
            if (strcmp(key, "limit") == 0) {
                int64_t limit = 0;
                if (lex_parse_i64(value, 1, 1000, &limit) != ST_OK) return ST_BAD_VALUE;
                spec->limit = limit;
            } else if (strcmp(key, "order") == 0 && (strcmp(value, "asc") == 0 || strcmp(value, "desc") == 0)) {
                spec->desc = strcmp(value, "desc") == 0;
            } else if (strcmp(key, "sort") == 0) {
                if (strcmp(value, "id") != 0 && strcmp(value, "risk") != 0 && strcmp(value, "severity") != 0 && strcmp(value, "confidence") != 0) return ST_BAD_VALUE;
                strncpy(spec->sort, value, sizeof(spec->sort) - 1);
                spec->sort[sizeof(spec->sort) - 1] = '\0';
            } else return ST_BAD_VALUE;
        } else if (numeric_key(key)) {
            if (spec->count >= PRED_MAX) return ST_RANGE;
            Pred *pred = &spec->preds[spec->count];
            int64_t low = strcmp(key, "severity") == 0 ? 1 : 0;
            int64_t high = strcmp(key, "severity") == 0 ? 10 : 100;
            if (lex_parse_i64(value, low, high, &pred->number) != ST_OK) return ST_BAD_VALUE;
            pred->op = op;
            strncpy(pred->key, key, sizeof(pred->key) - 1);
            pred->key[sizeof(pred->key) - 1] = '\0';
            spec->count++;
        } else if (op == CMP_EQ && (strcmp(key, "status") == 0 || strcmp(key, "source") == 0 || strcmp(key, "category") == 0) && text_value(key, value)) {
            if (spec->count >= PRED_MAX) return ST_RANGE;
            Pred *pred = &spec->preds[spec->count];
            pred->op = op;
            pred->number = 0;
            strncpy(pred->key, key, sizeof(pred->key) - 1);
            pred->key[sizeof(pred->key) - 1] = '\0';
            strncpy(pred->value, value, sizeof(pred->value) - 1);
            pred->value[sizeof(pred->value) - 1] = '\0';
            spec->count++;
        } else return ST_SYNTAX;
    }
    return ST_OK;
}

static bool match_pred(const DomThreat *threat, const Pred *pred) {
    if (strcmp(pred->key, "severity") == 0 || strcmp(pred->key, "confidence") == 0) {
        int64_t left = strcmp(pred->key, "severity") == 0 ? threat->severity : threat->confidence;
        if (pred->op == CMP_EQ) return left == pred->number;
        if (pred->op == CMP_GE) return left >= pred->number;
        if (pred->op == CMP_LE) return left <= pred->number;
        if (pred->op == CMP_GT) return left > pred->number;
        return left < pred->number;
    }
    const char *actual = threat->status;
    if (strcmp(pred->key, "source") == 0) actual = threat->source;
    if (strcmp(pred->key, "category") == 0) actual = threat->category;
    return strcmp(actual, pred->value) == 0;
}

static int64_t rank_value(const DomThreat *threat, const char *key) {
    if (strcmp(key, "risk") == 0) return dom_risk(threat);
    if (strcmp(key, "severity") == 0) return threat->severity;
    return threat->confidence;
}

static void sort_id(DomThreat *rows, int count, int desc) {
    for (int index = 1; index < count; index++) {
        DomThreat key = rows[index];
        int hole = index;
        while (hole > 0 && (desc ? strcmp(rows[hole - 1].id, key.id) < 0 : strcmp(rows[hole - 1].id, key.id) > 0)) {
            rows[hole] = rows[hole - 1];
            hole--;
        }
        rows[hole] = key;
    }
}

static void sort_metric(DomThreat *rows, int count, const char *field, int desc) {
    for (int index = 1; index < count; index++) {
        DomThreat key = rows[index];
        int hole = index;
        while (hole > 0) {
            int64_t left = rank_value(&rows[hole - 1], field), right = rank_value(&key, field);
            if (desc ? left >= right : left <= right) break;
            rows[hole] = rows[hole - 1];
            hole--;
        }
        rows[hole] = key;
    }
}

StatusCode srch_filter(Registry *reg, char **tokens, int count) {
    FilterSpec spec;
    StatusCode status = parse_filter(tokens, count, &spec);
    if (status != ST_OK) return status;
    DomThreat rows[REG_MAX];
    int matched = 0;
    for (int index = 0; index < reg->count; index++) {
        bool keep = true;
        for (int p = 0; p < spec.count; p++) if (!match_pred(&reg->items[index], &spec.preds[p])) keep = false;
        if (keep) rows[matched++] = reg->items[index];
    }
    sort_id(rows, matched, 0);
    if (strcmp(spec.sort, "id") == 0) sort_id(rows, matched, spec.desc);
    else sort_metric(rows, matched, spec.sort, spec.desc);
    if (spec.limit >= 0 && spec.limit < matched) matched = (int)spec.limit;
    for (int index = 0; index < matched; index++) met_print_threat(&rows[index]);
    printf("COUNT %d\n", matched);
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *reg, char **keys, char **values, int count) {
    if (count == 0) return ST_BAD_ARG;
    for (int index = 0; index < count; index++) {
        if (strcmp(keys[index], "metric") != 0 && strcmp(keys[index], "top") != 0) return ST_BAD_ARG;
    }
    const char *metric = count > 1 || strcmp(keys[0], "metric") == 0 ? values[0] : "risk";
    if (strcmp(keys[0], "top") == 0 && count == 1) metric = "risk";
    int64_t top = 5;
    for (int index = 0; index < count; index++) {
        if (strcmp(keys[index], "top") == 0 && lex_parse_i64(values[index], 1, 100, &top) != ST_OK) return ST_BAD_VALUE;
    }
    if (strcmp(metric, "risk") != 0 && strcmp(metric, "severity") != 0 && strcmp(metric, "confidence") != 0) return ST_BAD_VALUE;
    DomThreat rows[REG_MAX];
    int total = reg->count;
    for (int index = 0; index < total; index++) rows[index] = reg->items[index];
    sort_id(rows, total, 0);
    sort_metric(rows, total, metric, 1);
    if (top < total) total = (int)top;
    for (int index = 0; index < total; index++) met_print_rank(index + 1, &rows[index], rank_value(&rows[index], metric));
    printf("TOTAL %d\n", total);
    return ST_OK;
}
