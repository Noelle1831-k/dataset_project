#include "common.h"

static void append_text(char out[], size_t cap, const char *text) {
    size_t used = strlen(out);
    if (used < cap - 1) strncat(out, text, cap - used - 1);
}

static int64_t clip_key(const Clip *clip, const char *sort) {
    if (strcmp(sort, "duration") == 0) return clip->duration;
    if (strcmp(sort, "fps") == 0) return clip->fps;
    return clip->quality;
}

static void sort_ids(const Clip *items[], int count) {
    int i, j;
    for (i = 1; i < count; i++) {
        const Clip *value = items[i];
        for (j = i - 1; j >= 0 && strcmp(items[j]->id, value->id) > 0; j--) items[j + 1] = items[j];
        items[j + 1] = value;
    }
}

void srch_query(const Registry *reg, const Args *args, char out[], size_t cap) {
    const char *mode = lex_get(args, "mode", "");
    if (strcmp(mode, "filter") == 0) {
        static const char *allowed[9] = {"mode", "min_duration", "max_duration", "fps",
            "min_quality", "max_quality", "sort", "order", "limit"};
        int64_t low = 0, high = 600000, minq = 0, maxq = 1000, limit = 20, fps = -1;
        int bad = 0, i, j, shown;
        const Clip *matches[MAX_CLIPS];
        int count = 0;
        const char *sort, *order;
        char line[512];
        if (!lex_only(args, allowed, 9)) { snprintf(out, cap, "ERR SYNTAX"); return; }
        if (lex_has(args, "min_duration")) bad |= !lex_bounded(lex_get(args, "min_duration", ""), 0, 600000, &low);
        if (lex_has(args, "max_duration")) bad |= !lex_bounded(lex_get(args, "max_duration", ""), 0, 600000, &high);
        if (lex_has(args, "min_quality")) bad |= !lex_bounded(lex_get(args, "min_quality", ""), 0, 1000, &minq);
        if (lex_has(args, "max_quality")) bad |= !lex_bounded(lex_get(args, "max_quality", ""), 0, 1000, &maxq);
        if (lex_has(args, "fps")) bad |= !lex_bounded(lex_get(args, "fps", ""), 1, 240, &fps);
        if (lex_has(args, "limit")) bad |= !lex_bounded(lex_get(args, "limit", ""), 1, 100, &limit);
        if (bad || low > high || minq > maxq) { snprintf(out, cap, "ERR ARG"); return; }
        sort = lex_get(args, "sort", "id");
        order = lex_get(args, "order", "asc");
        if ((strcmp(sort, "id") != 0 && strcmp(sort, "duration") != 0 &&
             strcmp(sort, "fps") != 0 && strcmp(sort, "quality") != 0)) {
            snprintf(out, cap, "ERR ARG"); return;
        }
        if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
            snprintf(out, cap, "ERR ARG"); return;
        }
        for (i = 0; i < reg->clip_count; i++) {
            const Clip *clip = &reg->clips[i];
            if (clip->duration >= low && clip->duration <= high &&
                clip->quality >= minq && clip->quality <= maxq &&
                (fps < 0 || clip->fps == fps)) matches[count++] = clip;
        }
        sort_ids(matches, count);
        if (strcmp(sort, "id") != 0) {
            for (i = 1; i < count; i++) {
                const Clip *value = matches[i];
                int descending = strcmp(order, "desc") == 0;
                for (j = i - 1; j >= 0; j--) {
                    int move = descending ? clip_key(matches[j], sort) < clip_key(value, sort)
                                          : clip_key(matches[j], sort) > clip_key(value, sort);
                    if (!move) break;
                    matches[j + 1] = matches[j];
                }
                matches[j + 1] = value;
            }
        } else if (strcmp(order, "desc") == 0) {
            for (i = 0; i < count / 2; i++) {
                const Clip *tmp = matches[i];
                matches[i] = matches[count - i - 1];
                matches[count - i - 1] = tmp;
            }
        }
        shown = count < limit ? count : (int)limit;
        snprintf(out, cap, "OK QUERY mode=filter count=%d", shown);
        for (i = 0; i < shown; i++) {
            met_render_clip(matches[i], line, sizeof(line));
            append_text(out, cap, "\n");
            append_text(out, cap, line);
        }
    } else if (strcmp(mode, "rank") == 0) {
        static const char *allowed[3] = {"mode", "metric", "limit"};
        typedef struct { char id[LEX_ID_CAP]; int64_t value; } Score;
        Score scores[MAX_PROJECTS];
        const char *metric;
        int64_t limit = 10, value;
        int i, j, count = 0, shown;
        char line[512];
        if (!lex_only(args, allowed, 3) || !lex_has(args, "metric")) {
            snprintf(out, cap, "ERR SYNTAX"); return;
        }
        metric = lex_get(args, "metric", "");
        if (strcmp(metric, "total") != 0 && strcmp(metric, "smooth") != 0 &&
            strcmp(metric, "clips") != 0) { snprintf(out, cap, "ERR ARG"); return; }
        if (lex_has(args, "limit") && !lex_bounded(lex_get(args, "limit", ""), 1, 100, &limit)) {
            snprintf(out, cap, "ERR ARG"); return;
        }
        for (i = 0; i < reg->project_count; i++) {
            const Project *p = &reg->projects[i];
            value = strcmp(metric, "total") == 0 ? p->total :
                (strcmp(metric, "smooth") == 0 ? p->smooth : p->clip_count);
            snprintf(scores[count].id, LEX_ID_CAP, "%s", p->id);
            scores[count++].value = value;
        }
        for (i = 1; i < count; i++) {
            Score item = scores[i];
            for (j = i - 1; j >= 0 && strcmp(scores[j].id, item.id) > 0; j--) scores[j + 1] = scores[j];
            scores[j + 1] = item;
        }
        for (i = 1; i < count; i++) {
            Score item = scores[i];
            for (j = i - 1; j >= 0 && scores[j].value < item.value; j--) scores[j + 1] = scores[j];
            scores[j + 1] = item;
        }
        shown = count < limit ? count : (int)limit;
        snprintf(out, cap, "OK QUERY mode=rank metric=%s count=%d", metric, shown);
        for (i = 0; i < shown; i++) {
            met_render_rank(i + 1, scores[i].id, scores[i].value, line, sizeof(line));
            append_text(out, cap, "\n"); append_text(out, cap, line);
        }
    } else if (strcmp(mode, "stats") == 0) {
        static const char *allowed[3] = {"mode", "scope", "metric"};
        const char *scope = lex_get(args, "scope", "clips");
        const char *metric = lex_get(args, "metric", "duration");
        int64_t values[MAX_CLIPS];
        int i, count = 0;
        Stats stats;
        if (!lex_only(args, allowed, 3)) { snprintf(out, cap, "ERR SYNTAX"); return; }
        if (strcmp(scope, "clips") == 0 &&
            (strcmp(metric, "duration") == 0 || strcmp(metric, "quality") == 0)) {
            for (i = 0; i < reg->clip_count; i++)
                values[count++] = strcmp(metric, "duration") == 0 ? reg->clips[i].duration : reg->clips[i].quality;
        } else if (strcmp(scope, "projects") == 0 &&
                   (strcmp(metric, "total") == 0 || strcmp(metric, "smooth") == 0)) {
            for (i = 0; i < reg->project_count; i++)
                values[count++] = strcmp(metric, "total") == 0 ? reg->projects[i].total : reg->projects[i].smooth;
        } else { snprintf(out, cap, "ERR ARG"); return; }
        met_summarize(values, count, &stats);
        met_render_stats(scope, metric, &stats, out, cap);
    } else {
        snprintf(out, cap, "ERR ARG");
    }
}
