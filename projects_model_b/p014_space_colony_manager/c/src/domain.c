#include "common.h"

static const PlanetSpec PLANETS[] = {
    {"mars", 1000, 300, 220, 0, 10, 5500},
    {"europa", 900, 240, 200, 10, 9, 6000},
    {"terra", 850, 220, 260, 0, 10, 5000},
};

static const BuildSpec BUILDS[] = {
    {"hab", 120, 40},
    {"lab", 180, 30},
    {"extractor", 150, 60},
    {"solar", 140, 20},
};

void lines_reset(LineBuffer *out) {
    out->count = 0;
    for (int index = 0; index < MAX_LINES; index++) {
        out->lines[index][0] = '\0';
    }
}

void lines_add(LineBuffer *out, const char *format, ...) {
    if (out->count >= MAX_LINES) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(out->lines[out->count], LINE_TEXT, format, args);
    va_end(args);
    out->count++;
}

void err_clear(Error *err) {
    err->text[0] = '\0';
}

void err_set(Error *err, const char *code, const char *detail) {
    if (detail != NULL && detail[0] != '\0') {
        snprintf(err->text, sizeof(err->text), "ERR %s %s", code, detail);
    } else {
        snprintf(err->text, sizeof(err->text), "ERR %s", code);
    }
}

bool err_failed(const Error *err) {
    return err->text[0] != '\0';
}

const PlanetSpec *dom_planet(const char *name) {
    for (size_t index = 0; index < sizeof(PLANETS) / sizeof(PLANETS[0]); index++) {
        if (strcmp(PLANETS[index].name, name) == 0) {
            return &PLANETS[index];
        }
    }
    return NULL;
}

const BuildSpec *dom_build(const char *kind) {
    for (size_t index = 0; index < sizeof(BUILDS) / sizeof(BUILDS[0]); index++) {
        if (strcmp(BUILDS[index].name, kind) == 0) {
            return &BUILDS[index];
        }
    }
    return NULL;
}

void dom_state_init(ColonyState *state, const char *name, const char *planet) {
    const PlanetSpec *spec = dom_planet(planet);
    memset(state, 0, sizeof(*state));
    snprintf(state->name, sizeof(state->name), "%s", name);
    snprintf(state->planet, sizeof(state->planet), "%s", planet);
    state->credits = spec->credits;
    state->alloy = spec->alloy;
    state->food = spec->food;
    state->research = spec->research;
    state->pop = spec->pop;
    state->morale = spec->morale;
}

bool dom_valid_name(const char *name) {
    const size_t length = strlen(name);
    if (length < 1 || length > 20 || !isalpha((unsigned char)name[0])) {
        return false;
    }
    for (size_t index = 1; index < length; index++) {
        const unsigned char ch = (unsigned char)name[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

i64 dom_structure_output(const char *kind, int level, const char *planet) {
    if (strcmp(kind, "hab") == 0) {
        return (i64)(8 * level);
    }
    if (strcmp(kind, "lab") == 0) {
        return (i64)(level + 2 + (strcmp(planet, "europa") == 0 ? 1 : 0));
    }
    if (strcmp(kind, "extractor") == 0) {
        return (i64)(2 * level + 3 + (strcmp(planet, "mars") == 0 ? 1 : 0));
    }
    return (i64)(level + 4);
}

void dom_label(const Structure *item, char *out, size_t size) {
    snprintf(out, size, "S%d", item->id);
}
