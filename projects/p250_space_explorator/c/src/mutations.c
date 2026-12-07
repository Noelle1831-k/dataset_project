#include "app.h"

static void set_text(char *target, size_t capacity, const char *source) {
    strncpy(target, source, capacity - 1);
    target[capacity - 1] = '\0';
}

const char *command_add(Store *state, char **tokens, int count) {
    if (count != 7) {
        return "ARG_COUNT";
    }
    const char *body_id = tokens[1];
    if (!valid_id(body_id)) {
        return "ID";
    }
    const char *name = tokens[2];
    if (!valid_name(name)) {
        return "NAME";
    }
    const char *body_type = tokens[3];
    if (!valid_type(body_type)) {
        return "TYPE";
    }
    int dist = 0;
    int radius = 0;
    int moons = 0;
    if (!parse_range(tokens[4], 0, 100000, &dist)) {
        return "VALUE";
    }
    if (!parse_range(tokens[5], 0, 100000, &radius)) {
        return "VALUE";
    }
    if (!parse_range(tokens[6], 0, 1000, &moons)) {
        return "VALUE";
    }
    Body body;
    memset(&body, 0, sizeof(body));
    set_text(body.id, sizeof(body.id), body_id);
    set_text(body.name, sizeof(body.name), name);
    set_text(body.type, sizeof(body.type), body_type);
    body.dist = dist;
    body.radius = radius;
    body.moons = moons;
    if (!insert_body(state, &body)) {
        return "DUP";
    }
    record_add(state, body_id);
    printf("OK ADD %s\n", body_id);
    return NULL;
}

const char *command_update(Store *state, char **tokens, int count) {
    if (count != 4) {
        return "ARG_COUNT";
    }
    const char *body_id = tokens[1];
    if (!valid_id(body_id)) {
        return "ID";
    }
    int index = find_body(state, body_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    const char *field = tokens[2];
    if (!valid_field(field)) {
        return "FIELD";
    }
    const char *text = tokens[3];
    int number = 0;
    if (strcmp(field, "name") == 0) {
        if (!valid_name(text)) {
            return "NAME";
        }
    } else if (strcmp(field, "type") == 0) {
        if (!valid_type(text)) {
            return "TYPE";
        }
    } else {
        int high = 100000;
        if (strcmp(field, "moons") == 0) {
            high = 1000;
        }
        if (!parse_range(text, 0, high, &number)) {
            return "VALUE";
        }
    }
    Body *body = &state->items[index];
    record_update(state, body);
    if (strcmp(field, "name") == 0) {
        set_text(body->name, sizeof(body->name), text);
    } else if (strcmp(field, "type") == 0) {
        set_text(body->type, sizeof(body->type), text);
    } else if (strcmp(field, "dist") == 0) {
        body->dist = number;
    } else if (strcmp(field, "radius") == 0) {
        body->radius = number;
    } else {
        body->moons = number;
    }
    printf("OK UPDATE %s\n", body_id);
    return NULL;
}

const char *command_delete(Store *state, char **tokens, int count) {
    if (count != 2) {
        return "ARG_COUNT";
    }
    const char *body_id = tokens[1];
    if (!valid_id(body_id)) {
        return "ID";
    }
    int index = find_body(state, body_id);
    if (index < 0) {
        return "NOT_FOUND";
    }
    record_delete(state, &state->items[index]);
    remove_body(state, body_id);
    printf("OK DELETE %s\n", body_id);
    return NULL;
}
