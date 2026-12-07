#include "app.h"

#define BYTES_PER_MB 1000000LL

long long footprint_total(State *state) {
    long long total = 0;
    for (int i = 0; i < state->cam_count; i += 1) {
        total += camera_footprint(&state->cams[i]);
    }
    return total;
}

int lower_median(const int *values, int count) {
    int arr[MAX_EVENTS];
    for (int i = 0; i < count; i += 1) {
        arr[i] = values[i];
    }
    int i = 1;
    while (i < count) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = key;
        i += 1;
    }
    if (count == 0) {
        return 0;
    }
    return arr[(count - 1) / 2];
}

void do_stats(State *state, const TokenList *tokens, Result *out) {
    if (tokens->count != 1) {
        result_add(out, "ERR ARG_COUNT");
        return;
    }
    int online = 0;
    int alert_cams = 0;
    int warn_cams = 0;
    for (int i = 0; i < state->cam_count; i += 1) {
        const Camera *cam = &state->cams[i];
        if (cam->active == 1) {
            online += 1;
        }
        const char *label = cam_state(cam);
        if (strcmp(label, "ALERT") == 0) {
            alert_cams += 1;
        } else if (strcmp(label, "WARN") == 0) {
            warn_cams += 1;
        }
    }
    int event_count = state->event_count;
    int severity_sum = 0;
    for (int i = 0; i < event_count; i += 1) {
        severity_sum += state->events[i];
    }
    int mean = 0;
    if (event_count > 0) {
        mean = severity_sum / event_count;
    }
    long long total_bytes = footprint_total(state);
    long long megabytes = total_bytes / BYTES_PER_MB;
    int median = lower_median(state->events, event_count);
    result_add(out, "STATS cams=%d online=%d alerts=%d warns=%d events=%d "
               "severity=%d bytes=%lld mb=%lld mean=%d median=%d",
               state->cam_count, online, alert_cams, warn_cams, event_count,
               severity_sum, total_bytes, megabytes, mean, median);
}
