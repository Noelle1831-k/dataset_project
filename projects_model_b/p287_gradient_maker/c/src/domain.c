#include "common.h"

void dom_init(Gradient *gradient, const char *id, const char *type, i64 angle) {
    memset(gradient, 0, sizeof(*gradient));
    snprintf(gradient->id, sizeof(gradient->id), "%s", id);
    snprintf(gradient->type, sizeof(gradient->type), "%s", type);
    gradient->angle = angle;
    gradient->opacity = 100;
    gradient->stop_count = 0;
}

Stop *dom_find(Gradient *gradient, i64 pos) {
    for (int i = 0; i < gradient->stop_count; i++) {
        if (gradient->stops[i].pos == pos) {
            return &gradient->stops[i];
        }
    }
    return NULL;
}

const Stop *dom_find_const(const Gradient *gradient, i64 pos) {
    for (int i = 0; i < gradient->stop_count; i++) {
        if (gradient->stops[i].pos == pos) {
            return &gradient->stops[i];
        }
    }
    return NULL;
}

bool dom_put_stop(Gradient *gradient, const Stop *stop) {
    Stop *existing = dom_find(gradient, stop->pos);
    if (existing != NULL) {
        *existing = *stop;
        return false;
    }
    if (gradient->stop_count >= GM_MAX_STOPS) {
        return false;
    }
    gradient->stops[gradient->stop_count] = *stop;
    gradient->stop_count += 1;
    for (int i = gradient->stop_count - 1; i > 0; i--) {
        if (gradient->stops[i - 1].pos <= gradient->stops[i].pos) {
            break;
        }
        Stop swap = gradient->stops[i - 1];
        gradient->stops[i - 1] = gradient->stops[i];
        gradient->stops[i] = swap;
    }
    return true;
}

bool dom_drop_stop(Gradient *gradient, i64 pos) {
    for (int i = 0; i < gradient->stop_count; i++) {
        if (gradient->stops[i].pos == pos) {
            for (int j = i; j + 1 < gradient->stop_count; j++) {
                gradient->stops[j] = gradient->stops[j + 1];
            }
            gradient->stop_count -= 1;
            return true;
        }
    }
    return false;
}

void dom_describe(const Gradient *gradient, char *out, size_t size) {
    snprintf(out, size, "id=%s type=%s angle=%" PRId64 " stops=%d opacity=%" PRId64,
             gradient->id, gradient->type, gradient->angle,
             gradient->stop_count, gradient->opacity);
}

void dom_format_color(const i64 rgb[3], char *out, size_t size) {
    snprintf(out, size, "%02" PRIX64 "%02" PRIX64 "%02" PRIX64,
             (uint64_t)rgb[0], (uint64_t)rgb[1], (uint64_t)rgb[2]);
}
