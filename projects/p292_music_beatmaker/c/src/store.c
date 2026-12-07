#include "app.h"

void copy_text(char *dest, size_t cap, const char *src) {
    if (cap == 0) {
        return;
    }
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < cap) {
        dest[index] = src[index];
        index += 1;
    }
    dest[index] = '\0';
}

App make_app(void) {
    App app;
    memset(&app, 0, sizeof(app));
    app.bpm = 120;
    app.swing = 50;
    app.grid = 4;
    app.hit_count = 0;
    app.history_count = 0;
    return app;
}

Hit *find_hit(App *app, const char *id) {
    for (int index = 0; index < app->hit_count; index += 1) {
        if (strcmp(app->hits[index].id, id) == 0) {
            return &app->hits[index];
        }
    }
    return NULL;
}

int put_hit(App *app, const Hit *hit) {
    Hit *existing = find_hit(app, hit->id);
    if (existing != NULL) {
        *existing = *hit;
        return 1;
    }
    if (app->hit_count >= MAX_HITS) {
        return 0;
    }
    app->hits[app->hit_count] = *hit;
    app->hit_count += 1;
    return 1;
}

int drop_hit(App *app, const char *id) {
    for (int index = 0; index < app->hit_count; index += 1) {
        if (strcmp(app->hits[index].id, id) == 0) {
            for (int move = index; move + 1 < app->hit_count; move += 1) {
                app->hits[move] = app->hits[move + 1];
            }
            app->hit_count -= 1;
            return 1;
        }
    }
    return 0;
}

int distinct_sounds(const App *app) {
    char seen[MAX_HITS][MAX_SOUND];
    int count = 0;
    for (int index = 0; index < app->hit_count; index += 1) {
        bool found = false;
        for (int scan = 0; scan < count; scan += 1) {
            if (strcmp(seen[scan], app->hits[index].sound) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            copy_text(seen[count], MAX_SOUND, app->hits[index].sound);
            count += 1;
        }
    }
    return count;
}

int distinct_steps(const App *app) {
    bool seen[64] = {false};
    int count = 0;
    for (int index = 0; index < app->hit_count; index += 1) {
        int step = app->hits[index].step;
        if (!seen[step]) {
            seen[step] = true;
            count += 1;
        }
    }
    return count;
}
