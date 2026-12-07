#include "app.h"

#define KERNEL_RADIUS 3

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int exposure_of(int length_m) {
    int value = (length_m / 500) * 60;
    if (value > 600) {
        return 600;
    }
    return value;
}

int peak_shift(int hour) {
    if (hour >= 7 && hour <= 9) {
        return 900;
    }
    if (hour >= 17 && hour <= 19) {
        return 1100;
    }
    if (hour <= 4) {
        return -700;
    }
    return 0;
}

int kernel_weight(int hour, int other) {
    int delta = hour - other;
    if (delta < 0) {
        delta = -delta;
    }
    if (delta > 12) {
        delta = 24 - delta;
    }
    if (delta > KERNEL_RADIUS) {
        return 0;
    }
    return 4 - delta;
}

static int free_speed_of(const char *cls) {
    if (strcmp(cls, "arterial") == 0) {
        return 55;
    }
    if (strcmp(cls, "highway") == 0) {
        return 90;
    }
    if (strcmp(cls, "express") == 0) {
        return 110;
    }
    return 40;
}

static int base_risk_of(const char *cls) {
    if (strcmp(cls, "arterial") == 0) {
        return 3600;
    }
    if (strcmp(cls, "highway") == 0) {
        return 3200;
    }
    if (strcmp(cls, "express") == 0) {
        return 2800;
    }
    return 3000;
}

int obs_risk(const Segment *seg, const Obs *slot) {
    int free_speed = free_speed_of(seg->cls);
    int deficit = 0;
    if (slot->speed < free_speed) {
        deficit = ((free_speed - slot->speed) * 10000) / free_speed;
    }
    deficit = clamp_int(deficit, 0, 10000);
    int capacity = seg->lanes * 1200;
    int density = clamp_int((slot->vehicles * 10000) / capacity, 0, 10000);
    int value = (slot->occ * 6 + deficit * 3 + density) / 10;
    return clamp_int(value, 0, 10000);
}

int forecast(Segment *seg, int hour) {
    int numerator = 0;
    int denominator = 0;
    int other = 0;
    while (other < 24) {
        Obs *slot = slot_of(seg, other);
        if (slot != NULL) {
            int weight = kernel_weight(hour, other);
            if (weight > 0) {
                numerator += weight * obs_risk(seg, slot);
                denominator += weight;
            }
        }
        other += 1;
    }
    int base = 0;
    if (denominator > 0) {
        base = numerator / denominator;
    } else {
        base = base_risk_of(seg->cls);
    }
    int total = base + exposure_of(seg->length_m) + peak_shift(hour);
    return clamp_int(total, 0, 10000);
}

void peak_risk(Segment *seg, int *risk, int *hour_out) {
    int best = -1;
    int best_hour = 0;
    int hour = 0;
    while (hour < 24) {
        int value = forecast(seg, hour);
        if (value > best) {
            best = value;
            best_hour = hour;
        }
        hour += 1;
    }
    *risk = best;
    *hour_out = best_hour;
}

void cmd_predict(Store *st, char *tokens[], char *out, int cap) {
    const char *err = NULL;
    Segment *seg = query_find(st, tokens[1], &err);
    if (seg == NULL) {
        out_add(out, cap, "%s", err);
        return;
    }
    int hour = 0;
    if (!parse_bounded(tokens[2], 0, MAX_HOUR, &hour, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    int value = forecast(seg, hour);
    out_add(out, cap, "PRED %d %d %d %s", seg->sid, hour, value, level_for(value));
}

void cmd_rank(Store *st, char *tokens[], char *out, int cap) {
    int k = 0;
    const char *err = NULL;
    if (!parse_bounded(tokens[1], 1, 256, &k, &err)) {
        out_add(out, cap, "%s", err);
        return;
    }
    Segment *all[MAX_SEGMENTS];
    int total = store_collect(st, all, MAX_SEGMENTS);
    int risks[MAX_SEGMENTS];
    int sids[MAX_SEGMENTS];
    int hours[MAX_SEGMENTS];
    int i = 0;
    while (i < total) {
        int risk = 0;
        int hour = 0;
        peak_risk(all[i], &risk, &hour);
        risks[i] = risk;
        sids[i] = all[i]->sid;
        hours[i] = hour;
        i += 1;
    }
    int a = 1;
    while (a < total) {
        int cr = risks[a];
        int cs = sids[a];
        int ch = hours[a];
        int b = a - 1;
        while (b >= 0) {
            int moved = 0;
            if (risks[b] < cr) {
                moved = 1;
            } else if (risks[b] == cr && sids[b] > cs) {
                moved = 1;
            }
            if (!moved) {
                break;
            }
            risks[b + 1] = risks[b];
            sids[b + 1] = sids[b];
            hours[b + 1] = hours[b];
            b -= 1;
        }
        risks[b + 1] = cr;
        sids[b + 1] = cs;
        hours[b + 1] = ch;
        a += 1;
    }
    int emitted = 0;
    i = 0;
    while (i < total) {
        if (i >= k) {
            break;
        }
        out_add(out, cap, "%sRANK %d %d %d %d", emitted > 0 ? "\n" : "", emitted + 1,
                sids[i], hours[i], risks[i]);
        emitted += 1;
        i += 1;
    }
    out_add(out, cap, "%sTOTAL %d", emitted > 0 ? "\n" : "", emitted);
}
