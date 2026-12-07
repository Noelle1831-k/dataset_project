#include "app.h"

const char *add_hit(App *app, const char *id, const char *sound, int step, int vel) {
    if (find_hit(app, id) != NULL) {
        return "DUP";
    }
    if (app->hit_count >= MAX_HITS) {
        return "CAP";
    }
    Hit hit;
    copy_text(hit.id, MAX_ID, id);
    copy_text(hit.sound, MAX_SOUND, sound);
    hit.step = step;
    hit.vel = vel;
    if (!put_hit(app, &hit)) {
        return "CAP";
    }
    push_undo(app, KIND_ADD, id, NULL);
    return NULL;
}

const char *set_hit(App *app, const char *id, const char *field,
                    const char *sound_value, int number_value) {
    Hit *hit = find_hit(app, id);
    if (hit == NULL) {
        return "NOTFOUND";
    }
    Hit old = *hit;
    if (strcmp(field, "sound") == 0) {
        copy_text(hit->sound, MAX_SOUND, sound_value);
    } else if (strcmp(field, "step") == 0) {
        hit->step = number_value;
    } else if (strcmp(field, "vel") == 0) {
        hit->vel = number_value;
    } else {
        return "FIELD";
    }
    push_undo(app, KIND_SET, id, &old);
    return NULL;
}

const char *delete_hit(App *app, const char *id) {
    Hit *hit = find_hit(app, id);
    if (hit == NULL) {
        return "NOTFOUND";
    }
    Hit old = *hit;
    if (!drop_hit(app, id)) {
        return "NOTFOUND";
    }
    push_undo(app, KIND_DEL, id, &old);
    return NULL;
}

void change_config(App *app, int bpm, int swing, int grid) {
    app->bpm = bpm;
    app->swing = swing;
    app->grid = grid;
}
