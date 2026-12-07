#include "app.h"

const char *level_for(int value) {
    if (value >= 8000) {
        return "SEVERE";
    }
    if (value >= 6000) {
        return "HIGH";
    }
    if (value >= 4000) {
        return "MODERATE";
    }
    if (value >= 2000) {
        return "LIGHT";
    }
    return "CLEAR";
}

void cmd_stats(Store *st, char *tokens[], char *out, int cap) {
    const char *err = NULL;
    Segment *seg = query_find(st, tokens[1], &err);
    if (seg == NULL) {
        out_add(out, cap, "%s", err);
        return;
    }
    int hours[MAX_OBS_PER_SEG];
    const Obs *slots[MAX_OBS_PER_SEG];
    int count = observed_hours(seg, hours, slots, MAX_OBS_PER_SEG);
    if (count == 0) {
        out_add(out, cap, "STATS %d 0 0 0 -1 0", seg->sid);
        return;
    }
    int vehicles = 0;
    int speeds = 0;
    int occ = 0;
    int i = 0;
    while (i < count) {
        vehicles += slots[i]->vehicles;
        speeds += slots[i]->speed;
        occ += slots[i]->occ;
        i += 1;
    }
    int peak_hour = -1;
    int peak_value = -1;
    i = 0;
    while (i < count) {
        if (slots[i]->vehicles > peak_value) {
            peak_value = slots[i]->vehicles;
            peak_hour = hours[i];
        }
        i += 1;
    }
    int mean_speed = speeds / count;
    int mean_occ = occ / count;
    out_add(out, cap, "STATS %d %d %d %d %d %d", seg->sid, count, vehicles, mean_speed, peak_hour, mean_occ);
}
