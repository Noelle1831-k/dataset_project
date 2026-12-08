#include "common.h"

void lb_push(LineBuf *buf, const char *text) {
    if (buf->count >= LINES_MAX) {
        return;
    }
    snprintf(buf->rows[buf->count], LINE_TEXT, "%s", text);
    buf->count += 1;
}

void lb_printf(LineBuf *buf, const char *fmt, ...) {
    if (buf->count >= LINES_MAX) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf->rows[buf->count], LINE_TEXT, fmt, args);
    va_end(args);
    buf->count += 1;
}

int64_t met_score(const Challenge *challenge) {
    int64_t need = challenge->players * 50;
    int64_t fit = challenge->resources >= need
                      ? 50
                      : (challenge->resources * 50) / need;
    int64_t distance = challenge->players >= 4
                           ? challenge->players - 4
                           : 4 - challenge->players;
    int64_t balance = 40 - distance * 10;
    int64_t targets = dom_targets(challenge);
    int64_t mission = targets < 300 ? targets : 300;
    return 100 + balance + challenge->difficulty * 25 + mission + fit;
}

const char *met_tier(int64_t score) {
    if (score >= 480) {
        return "ELITE";
    }
    if (score >= 380) {
        return "STRONG";
    }
    if (score >= 280) {
        return "BALANCED";
    }
    if (score >= 180) {
        return "FRAGILE";
    }
    return "BROKEN";
}

static void append_alert(char *out, size_t cap, size_t *used, const char *tag) {
    int written = snprintf(out + *used, cap - *used, "%s%s", *used > 0 ? "," : "", tag);
    if (written > 0) {
        *used += (size_t)written;
    }
}

void met_alerts(const Challenge *challenge, char *out, size_t cap) {
    size_t used = 0;
    int64_t need = challenge->players * 50;
    out[0] = '\0';
    if (challenge->players == 6 && challenge->resources < 300) {
        append_alert(out, cap, &used, "OVERCROWDED");
    }
    if (challenge->difficulty == 5 && challenge->players <= 2) {
        append_alert(out, cap, &used, "BRUTAL");
    }
    if (challenge->resources < need && challenge->mission_count >= 3) {
        append_alert(out, cap, &used, "STARVED");
    }
    if (challenge->difficulty <= 1 && dom_targets(challenge) < 20) {
        append_alert(out, cap, &used, "TRIVIAL");
    }
    if (used == 0) {
        snprintf(out, cap, "NONE");
    }
}

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

static int compare_ints(const void *lhs, const void *rhs) {
    int64_t left = *(const int64_t *)lhs;
    int64_t right = *(const int64_t *)rhs;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

int64_t met_median(const int64_t *values, int count) {
    int64_t *ordered = malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_ints);
    int mid = count / 2;
    int64_t result;
    if (count % 2 == 1) {
        result = ordered[mid];
    } else {
        result = (ordered[mid - 1] + ordered[mid]) / 2;
    }
    free(ordered);
    return result;
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    int64_t *ordered = malloc(sizeof(int64_t) * (size_t)count);
    if (ordered == NULL) {
        return 0;
    }
    memcpy(ordered, values, sizeof(int64_t) * (size_t)count);
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_ints);
    int index = (int)(((int64_t)(count - 1) * percent) / 100);
    int64_t result = ordered[index];
    free(ordered);
    return result;
}

void met_render_row(const Challenge *challenge, int64_t score, char *out, size_t cap) {
    snprintf(out, cap,
             "ROW id=%s board=%s players=%" PRId64 " difficulty=%" PRId64
             " resources=%" PRId64 " missions=%d targets=%" PRId64
             " score=%" PRId64 " tier=%s",
             challenge->cid, challenge->board, challenge->players,
             challenge->difficulty, challenge->resources,
             dom_mission_count(challenge), dom_targets(challenge), score,
             met_tier(score));
}

void met_render_summary(const int64_t *values, int count, char *out, size_t cap) {
    if (count == 0) {
        snprintf(out, cap, "SUMMARY mean=0 median=0 max=0 p90=0");
        return;
    }
    int64_t top = values[0];
    for (int i = 1; i < count; ++i) {
        if (values[i] > top) {
            top = values[i];
        }
    }
    snprintf(out, cap,
             "SUMMARY mean=%" PRId64 " median=%" PRId64 " max=%" PRId64
             " p90=%" PRId64,
             met_mean(values, count), met_median(values, count), top,
             met_percentile(values, count, 90));
}
