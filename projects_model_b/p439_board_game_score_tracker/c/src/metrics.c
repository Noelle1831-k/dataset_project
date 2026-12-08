#include "common.h"
#include <stdarg.h>

int64_t met_trunc_div(int64_t value, int64_t divisor) {
    int64_t sign = value < 0 ? -1 : 1;
    int64_t magnitude = value < 0 ? -value : value;
    return sign * (magnitude / divisor);
}

int64_t met_mean_bp(int64_t total, int64_t count) {
    if (count <= 0) {
        return 0;
    }
    return met_trunc_div(total * 10000, count);
}

int64_t met_median(const int64_t *values, size_t count) {
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return met_trunc_div(values[count / 2 - 1] + values[count / 2], 2);
}

int64_t met_percentile(const int64_t *values, size_t count, int64_t percent) {
    int64_t rank = ((int64_t)count * percent + 99) / 100;
    if (rank < 1) {
        rank = 1;
    }
    if (rank > (int64_t)count) {
        rank = (int64_t)count;
    }
    return values[(size_t)(rank - 1)];
}

int64_t met_outliers(const int64_t *values, size_t count, int64_t center) {
    int64_t total = 0;
    for (size_t index = 0; index < count; index++) {
        int64_t distance = values[index] - center;
        if (distance < 0) {
            distance = -distance;
        }
        if (distance >= 25) {
            total++;
        }
    }
    return total;
}

static int met_value_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a == b) {
        return 0;
    }
    return a < b ? -1 : 1;
}

StatusCode met_report(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err) {
    char game[GAME_MAX_LEN + 1];
    if (!lex_arity(tokens, 2, 2, err)) {
        return err->code;
    }
    if (!lex_decode_game(tokens->tokens[1], game, err)) {
        return err->code;
    }
    size_t cap = eng->reg->used == 0 ? 1 : eng->reg->used;
    Player *rows = (Player *)malloc(cap * sizeof(Player));
    if (rows == NULL) {
        err->code = ST_BAD_ARG;
        err->field = "memory";
        snprintf(err->value, sizeof(err->value), "0");
        return err->code;
    }
    size_t count = reg_collect(eng->reg, game, rows, eng->reg->used);
    if (count == 0) {
        free(rows);
        out_line(out, "OK REPORT game=%s count=0", game);
        return ST_OK;
    }
    int64_t *values = (int64_t *)malloc(count * sizeof(int64_t));
    if (values == NULL) {
        free(rows);
        err->code = ST_BAD_ARG;
        err->field = "memory";
        snprintf(err->value, sizeof(err->value), "0");
        return err->code;
    }
    for (size_t index = 0; index < count; index++) {
        values[index] = rows[index].score;
    }
    free(rows);
    qsort(values, count, sizeof(int64_t), met_value_cmp);
    int64_t total = 0;
    for (size_t index = 0; index < count; index++) {
        total += values[index];
    }
    int64_t center = met_median(values, count);
    out_line(out, "OK REPORT game=%s count=%" PRId64 " total=%" PRId64 " min=%" PRId64
                  " max=%" PRId64 " mean_bp=%" PRId64 " median_bp=%" PRId64
                  " p90=%" PRId64 " outliers=%" PRId64,
             game, (int64_t)count, total, values[0], values[count - 1],
             met_mean_bp(total, (int64_t)count), center * 10000,
             met_percentile(values, count, 90), met_outliers(values, count, center));
    free(values);
    return ST_OK;
}

const char *met_status_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUP: return "DUP";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_SYNTAX: return "SYNTAX";
        case ST_EMPTY: return "EMPTY";
        default: return "OK";
    }
}

void met_render_error(const OpError *err, char *buf, size_t cap) {
    snprintf(buf, cap, "ERR %s %s=%s", met_status_name(err->code), err->field, err->value);
}

void out_init(OutBuf *out) {
    out->len = 0;
    out->data[0] = '\0';
}

void out_line(OutBuf *out, const char *fmt, ...) {
    char line[1024];
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(line, sizeof(line), fmt, args);
    va_end(args);
    if (written < 0 || (size_t)written >= sizeof(line)) {
        return;
    }
    size_t needed = (size_t)written + 1;
    if (out->len + needed >= OUT_CAP) {
        return;
    }
    memcpy(out->data + out->len, line, (size_t)written);
    out->len += (size_t)written;
    out->data[out->len] = '\n';
    out->len++;
    out->data[out->len] = '\0';
}
