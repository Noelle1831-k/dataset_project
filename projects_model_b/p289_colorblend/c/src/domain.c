#include "common.h"

const char *dom_build(const char *ident, const char *color, int64_t opacity,
                      int64_t position, const char *direction, Entity *out) {
    const char *error;
    char canonical[COLOR_CAP];
    error = lex_id(ident);
    if (error != NULL) {
        return error;
    }
    error = lex_color(color, canonical);
    if (error != NULL) {
        return error;
    }
    error = lex_direction(direction);
    if (error != NULL) {
        return error;
    }
    if (opacity < 0 || opacity > 10000 || position < 0 || position > 10000) {
        return "RANGE";
    }
    strcpy(out->ident, ident);
    strcpy(out->color, canonical);
    out->opacity = opacity;
    out->position = position;
    strcpy(out->direction, direction);
    return NULL;
}

int64_t dom_strength(const Entity *entity) {
    return (entity->opacity * (entity->position + 10000)) / 20000;
}

const char *dom_with_changes(const Entity *entity, const Changes *changes,
                             Entity *out) {
    const char *color = changes->has_color ? changes->color : entity->color;
    const char *direction = changes->has_direction
                                ? changes->direction : entity->direction;
    int64_t opacity = changes->has_opacity ? changes->opacity : entity->opacity;
    int64_t position = changes->has_position
                           ? changes->position : entity->position;
    return dom_build(entity->ident, color, opacity, position, direction, out);
}

bool dom_same(const Entity *left, const Entity *right) {
    return strcmp(left->ident, right->ident) == 0 &&
           strcmp(left->color, right->color) == 0 &&
           left->opacity == right->opacity &&
           left->position == right->position &&
           strcmp(left->direction, right->direction) == 0;
}

int dom_direction_rank(const char *direction) {
    if (strcmp(direction, "horizontal") == 0) return 0;
    if (strcmp(direction, "vertical") == 0) return 1;
    if (strcmp(direction, "diagonal") == 0) return 2;
    return 3;
}
