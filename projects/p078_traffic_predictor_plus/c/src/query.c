#include "app.h"

int hour_average(const Segment *seg, int hour) {
    int count = seg->obs_cnt[hour];
    if (count <= 0) {
        return 0;
    }
    return seg->obs_sum[hour] / count;
}

int incident_penalty(const Segment *seg, int hour) {
    int penalty = 0;
    int i = 0;
    while (i < seg->inc_count) {
        int ih = seg->incidents[i].hour;
        int severity = seg->incidents[i].severity;
        int distance = hour - ih;
        if (ih <= hour && distance <= INCIDENT_WINDOW) {
            int value = severity * 400 - distance * 80;
            if (value > 0) {
                penalty += value;
            }
        }
        i += 1;
    }
    return penalty;
}

int predict_score(const Segment *seg, int hour) {
    int average = hour_average(seg, hour);
    int base = (average * 10000) / seg->capacity;
    if (base > 15000) {
        base = 15000;
    }
    int trend = 0;
    if (hour > 0 && seg->obs_cnt[hour - 1] > 0) {
        int previous = hour_average(seg, hour - 1);
        int delta = average - previous;
        if (delta >= 0) {
            trend = (delta * 3000) / seg->capacity;
        } else {
            int magnitude = ((-delta) * 3000) / seg->capacity;
            trend = -magnitude;
        }
    }
    int score = base + trend + incident_penalty(seg, hour);
    if (score < 0) {
        score = 0;
    }
    if (score > MAX_SCORE) {
        score = MAX_SCORE;
    }
    return score;
}

int travel_cost(const Segment *seg, int hour) {
    long long raw = (long long)seg->length * (long long)(1000 + predict_score(seg, hour));
    long long cost = raw / 1000;
    if (cost < 1) {
        cost = 1;
    }
    return (int)cost;
}

typedef struct {
    char name[MAX_ID + 1];
    long long cost;
    int hops;
    bool active;
    bool done;
    char parent[MAX_ID + 1];
} Label;

static int label_find(const Label *labels, int count, const char *name) {
    int i = 0;
    while (i < count) {
        if (labels[i].active && strcmp(labels[i].name, name) == 0) {
            return i;
        }
        i += 1;
    }
    return -1;
}

static int label_ensure(Label *labels, int *count, const char *name) {
    int idx = label_find(labels, *count, name);
    if (idx >= 0) {
        return idx;
    }
    if (*count >= MAX_NODES) {
        return -1;
    }
    idx = *count;
    snprintf(labels[idx].name, MAX_ID + 1, "%s", name);
    labels[idx].cost = 0;
    labels[idx].hops = 0;
    labels[idx].active = false;
    labels[idx].done = false;
    labels[idx].parent[0] = '\0';
    *count += 1;
    return idx;
}

static bool better_label(const Label *left, const Label *right) {
    if (left->cost != right->cost) {
        return left->cost < right->cost;
    }
    if (left->hops != right->hops) {
        return left->hops < right->hops;
    }
    return strcmp(left->name, right->name) < 0;
}

bool shortest_path(const Store *s, const char *source, const char *target, int hour,
                   long long *cost, int *hops, char path[][MAX_ID + 1],
                   int *path_len) {
    *path_len = 0;
    if (strcmp(source, target) == 0) {
        snprintf(path[0], MAX_ID + 1, "%s", source);
        *path_len = 1;
        *cost = 0;
        *hops = 0;
        return true;
    }
    Label labels[MAX_NODES];
    int count = 0;
    int src = label_ensure(labels, &count, source);
    if (src < 0) {
        return false;
    }
    labels[src].cost = 0;
    labels[src].hops = 0;
    labels[src].active = true;
    while (true) {
        int best = -1;
        int i = 0;
        while (i < count) {
            if (labels[i].active && !labels[i].done) {
                if (best < 0 || better_label(&labels[i], &labels[best])) {
                    best = i;
                }
            }
            i += 1;
        }
        if (best < 0) {
            break;
        }
        labels[best].done = true;
        if (strcmp(labels[best].name, target) == 0) {
            break;
        }
        Segment *options[MAX_SEGMENTS];
        int total = store_outgoing(s, labels[best].name, options);
        int j = 0;
        while (j < total) {
            Segment *seg = options[j];
            long long ncost = labels[best].cost + (long long)travel_cost(seg, hour);
            int nhops = labels[best].hops + 1;
            int idx = label_ensure(labels, &count, seg->to);
            if (idx < 0) {
                j += 1;
                continue;
            }
            Label *slot = &labels[idx];
            if (!slot->done) {
                bool improve = !slot->active || ncost < slot->cost ||
                               (ncost == slot->cost && nhops < slot->hops);
                if (improve) {
                    slot->cost = ncost;
                    slot->hops = nhops;
                    slot->active = true;
                    snprintf(slot->parent, MAX_ID + 1, "%s", labels[best].name);
                }
            }
            j += 1;
        }
    }
    int final = label_find(labels, count, target);
    if (final < 0) {
        return false;
    }
    char reversed[MAX_PATH][MAX_ID + 1];
    int depth = 0;
    char cursor[MAX_ID + 1];
    snprintf(cursor, MAX_ID + 1, "%s", target);
    while (true) {
        if (depth >= MAX_PATH) {
            return false;
        }
        snprintf(reversed[depth], MAX_ID + 1, "%s", cursor);
        depth += 1;
        if (strcmp(cursor, source) == 0) {
            break;
        }
        int idx = label_find(labels, count, cursor);
        if (idx < 0) {
            return false;
        }
        snprintf(cursor, MAX_ID + 1, "%s", labels[idx].parent);
        if (cursor[0] == '\0') {
            return false;
        }
    }
    int k = 0;
    while (k < depth) {
        snprintf(path[k], MAX_ID + 1, "%s", reversed[depth - 1 - k]);
        k += 1;
    }
    *path_len = depth;
    *cost = labels[final].cost;
    *hops = labels[final].hops;
    return true;
}
