#include "common.h"

bool dom_valid_token(const char *text, size_t limit) {
    size_t index;
    if (text == NULL || text[0] == '\0' || strlen(text) > limit) {
        return false;
    }
    for (index = 0; text[index] != '\0'; ++index) {
        unsigned char byte = (unsigned char)text[index];
        if (!isalnum(byte) && byte != '_' && byte != '-') {
            return false;
        }
    }
    return true;
}

StatusCode dom_make_entity(const char *id, const char *name, const char *kind,
                           int risk, int seq, Entity *out, const char **error) {
    if (!dom_valid_token(id, SW_MAX_ID)) {
        *error = "BAD_ID";
        return ST_BAD_ARG;
    }
    if (!dom_valid_token(name, SW_MAX_NAME)) {
        *error = "BAD_NAME";
        return ST_BAD_ARG;
    }
    if (strcmp(kind, "process") != 0 && strcmp(kind, "file") != 0 &&
        strcmp(kind, "log") != 0) {
        *error = "BAD_KIND";
        return ST_BAD_ARG;
    }
    if (risk < 0 || risk > 100) {
        *error = "BAD_RISK";
        return ST_BAD_ARG;
    }
    strcpy(out->id, id);
    strcpy(out->name, name);
    strcpy(out->kind, kind);
    out->risk = risk;
    strcpy(out->status, "active");
    out->seq = seq;
    return ST_OK;
}

void dom_clone_entity(Entity *out, const Entity *source) {
    strcpy(out->id, source->id);
    strcpy(out->name, source->name);
    strcpy(out->kind, source->kind);
    out->risk = source->risk;
    strcpy(out->status, source->status);
    out->seq = source->seq;
}

bool dom_is_alert(const Entity *entity) {
    return strcmp(entity->status, "active") == 0 &&
           entity->risk >= SW_HIGH_RISK;
}
