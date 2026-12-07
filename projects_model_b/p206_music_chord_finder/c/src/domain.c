#include "common.h"

StatusCode dom_number(const char *field, const char *text, int64_t *out) {
    if (strcmp(field, "id") == 0) {
        return lex_parse_int(text, 1, 9999, out) ? ST_OK : ST_BAD_ARG;
    }
    if (strcmp(field, "beats") == 0) {
        return lex_parse_int(text, 1, 16, out) ? ST_OK : ST_BAD_ARG;
    }
    if (strcmp(field, "velocity") == 0) {
        return lex_parse_int(text, 40, 120, out) ? ST_OK : ST_BAD_ARG;
    }
    return ST_BAD_ARG;
}

StatusCode dom_token(const char *field, const char *value, char *out, size_t cap) {
    static const char *roots[] = {"C", "D", "E", "F", "G", "A", "B"};
    static const char *qualities[] = {
        "maj", "min", "dom7", "dim", "aug", "sus2", "sus4"};
    const char **choices = NULL;
    size_t total = 0;
    if (strcmp(field, "chord") == 0) {
        choices = roots;
        total = sizeof roots / sizeof roots[0];
    } else if (strcmp(field, "quality") == 0) {
        choices = qualities;
        total = sizeof qualities / sizeof qualities[0];
    } else {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < total; ++i) {
        if (strcmp(choices[i], value) == 0 && strlen(value) < cap) {
            memcpy(out, value, strlen(value) + 1);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode dom_build(const ArgList *args, Event *out) {
    if (args->count != 5 || !lex_has(args, "id") || !lex_has(args, "chord")
        || !lex_has(args, "quality") || !lex_has(args, "beats")
        || !lex_has(args, "velocity")) {
        return ST_BAD_ARG;
    }
    Event event;
    memset(&event, 0, sizeof event);
    if (dom_number("id", lex_get(args, "id"), &event.id) != ST_OK
        || dom_number("beats", lex_get(args, "beats"), &event.beats) != ST_OK
        || dom_number("velocity", lex_get(args, "velocity"), &event.velocity) != ST_OK
        || dom_token("chord", lex_get(args, "chord"), event.chord,
                     sizeof event.chord) != ST_OK
        || dom_token("quality", lex_get(args, "quality"), event.quality,
                     sizeof event.quality) != ST_OK) {
        return ST_BAD_ARG;
    }
    *out = event;
    return ST_OK;
}

StatusCode dom_patch(const Event *base, const ArgList *patch, Event *out) {
    if (patch->count == 0) {
        return ST_BAD_ARG;
    }
    Event changed = *base;
    for (int i = 0; i < patch->count; ++i) {
        const KeyValue *pair = &patch->items[i];
        if (strcmp(pair->key, "chord") == 0) {
            if (dom_token("chord", pair->value, changed.chord,
                          sizeof changed.chord) != ST_OK) {
                return ST_BAD_ARG;
            }
        } else if (strcmp(pair->key, "quality") == 0) {
            if (dom_token("quality", pair->value, changed.quality,
                          sizeof changed.quality) != ST_OK) {
                return ST_BAD_ARG;
            }
        } else if (strcmp(pair->key, "beats") == 0) {
            if (dom_number("beats", pair->value, &changed.beats) != ST_OK) {
                return ST_BAD_ARG;
            }
        } else if (strcmp(pair->key, "velocity") == 0) {
            if (dom_number("velocity", pair->value, &changed.velocity) != ST_OK) {
                return ST_BAD_ARG;
            }
        } else {
            return ST_BAD_ARG;
        }
    }
    *out = changed;
    return ST_OK;
}

void dom_fields(const Event *event, char *buf, size_t cap) {
    snprintf(buf, cap, "id=%" PRId64 " chord=%s quality=%s beats=%" PRId64
             " velocity=%" PRId64, event->id, event->chord, event->quality,
             event->beats, event->velocity);
}

void dom_render(const Event *event, char *buf, size_t cap) {
    char fields[LINE_CAP];
    dom_fields(event, fields, sizeof fields);
    snprintf(buf, cap, "EVENT %s", fields);
}
