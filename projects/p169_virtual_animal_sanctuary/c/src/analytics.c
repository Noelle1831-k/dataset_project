#include "app.h"

int average(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

char dominant_zone(const State *state) {
    char best_zone = '-';
    int best_count = 0;
    for (char zone = 'A'; zone <= 'D'; zone += 1) {
        int count = 0;
        for (int i = 0; i < state->count; i += 1) {
            if (state->animals[i].zone == zone) {
                count += 1;
            }
        }
        if (count > best_count) {
            best_count = count;
            best_zone = zone;
        }
    }
    return best_zone;
}

void stats(State *state, char tokens[][MAX_TOKEN], int ntok, char *out, size_t cap) {
    (void)tokens;
    if (ntok != 1) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    int count = state->count;
    int total_health = 0;
    int total_age = 0;
    int total_score = 0;
    int alerts = 0;
    for (int i = 0; i < count; i += 1) {
        const Animal *animal = &state->animals[i];
        total_health += animal->health;
        total_age += animal->age;
        total_score += wellness(animal);
        if (animal->health < 25) {
            alerts += 1;
        }
    }
    buf_add(out, cap, "STATS count=");
    buf_add_int(out, cap, count);
    buf_add(out, cap, " avg_health=");
    buf_add_int(out, cap, average(total_health, count));
    buf_add(out, cap, " avg_age=");
    buf_add_int(out, cap, average(total_age, count));
    buf_add(out, cap, " food_left=");
    buf_add_int(out, cap, state->food);
    buf_add(out, cap, " alerts=");
    buf_add_int(out, cap, alerts);
    buf_add(out, cap, " released=");
    buf_add_int(out, cap, state->released);
    buf_add(out, cap, " best_zone=");
    char zone_text[2];
    zone_text[0] = dominant_zone(state);
    zone_text[1] = '\0';
    buf_add(out, cap, zone_text);
    buf_add(out, cap, " wellness=");
    buf_add_int(out, cap, total_score);
}
