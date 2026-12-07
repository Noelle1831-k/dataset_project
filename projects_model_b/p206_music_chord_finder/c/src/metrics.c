#include "common.h"

const char *status_text(StatusCode status) {
    switch (status) {
    case ST_BAD_ARG: return "ERR ARG";
    case ST_NOT_FOUND: return "ERR NOT_FOUND";
    case ST_EMPTY: return "ERR EMPTY";
    case ST_EXISTS: return "ERR EXISTS";
    case ST_NO_HISTORY: return "ERR NO_HISTORY";
    case ST_SYNTAX: return "ERR SYNTAX";
    default: return "OK";
    }
}

void out_error(Outcome *out, StatusCode status) {
    out->status = status;
    out->count = 1;
    snprintf(out->lines[0], LINE_CAP, "%s", status_text(status));
}

void out_ok(Outcome *out) {
    out->status = ST_OK;
    out->count = 0;
}

void out_line(Outcome *out, const char *line) {
    if (out->count < MAX_OUT) {
        snprintf(out->lines[out->count], LINE_CAP, "%s", line);
        out->count += 1;
    }
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static const char *top_label(const Event *events, int count, bool quality) {
    static const char *roots[] = {"A", "B", "C", "D", "E", "F", "G"};
    static const char *qualities[] = {
        "aug", "dim", "dom7", "maj", "min", "sus2", "sus4"};
    static const char *empty = "";
    const char **choices = quality ? qualities : roots;
    size_t total = quality ? sizeof qualities / sizeof qualities[0]
                           : sizeof roots / sizeof roots[0];
    const char *winner = empty;
    int best = -1;
    for (size_t c = 0; c < total; ++c) {
        int tally = 0;
        for (int i = 0; i < count; ++i) {
            const char *label = quality ? events[i].quality : events[i].chord;
            if (strcmp(label, choices[c]) == 0) {
                tally += 1;
            }
        }
        if (tally > best) {
            winner = choices[c];
            best = tally;
        }
    }
    return winner;
}

void met_report(const Event *events, int count, Outcome *out) {
    if (count == 0) {
        out_error(out, ST_EMPTY);
        return;
    }
    int64_t velocities[MAX_EVENTS];
    int64_t total_beats = 0;
    int64_t total_velocity = 0;
    for (int i = 0; i < count; ++i) {
        velocities[i] = events[i].velocity;
        total_beats += events[i].beats;
        total_velocity += events[i].velocity;
    }
    qsort(velocities, (size_t)count, sizeof velocities[0], compare_i64);
    int64_t median = count % 2 == 1
        ? velocities[count / 2]
        : (velocities[count / 2 - 1] + velocities[count / 2]) / 2;
    char line[LINE_CAP];
    snprintf(line, sizeof line,
             "REPORT count=%d total_beats=%" PRId64 " mean_velocity=%" PRId64
             " median_velocity=%" PRId64 " min_velocity=%" PRId64
             " max_velocity=%" PRId64 " top_chord=%s top_quality=%s",
             count, total_beats, total_velocity / count, median, velocities[0],
             velocities[count - 1], top_label(events, count, false),
             top_label(events, count, true));
    out_ok(out);
    out_line(out, line);
}
