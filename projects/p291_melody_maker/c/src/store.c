#include "app.h"

const Style STYLES[5] = {
    {"RAW", 60, 4095u},
    {"POP", 120, (1u << 0) | (1u << 2) | (1u << 4) | (1u << 5) | (1u << 7) | (1u << 9) | (1u << 11)},
    {"JAZZ", 96, (1u << 0) | (1u << 3) | (1u << 5) | (1u << 6) | (1u << 7) | (1u << 10)},
    {"FOLK", 100, (1u << 0) | (1u << 2) | (1u << 4) | (1u << 7) | (1u << 9)},
    {"CLASSICAL", 88, (1u << 0) | (1u << 2) | (1u << 3) | (1u << 5) | (1u << 7) | (1u << 8) | (1u << 11)},
};

const int STYLE_COUNT = 5;

void store_init(Store *st)
{
    int i;
    st->count = 0;
    st->style_idx = 0;
    for (i = 0; i < MAX_EVENTS; i += 1) {
        st->events[i].id[0] = '\0';
        st->events[i].pitch = 0;
        st->events[i].dur = 0;
        st->events[i].vel = 0;
    }
}

int store_find(const Store *st, const char *sid)
{
    int i;
    for (i = 0; i < st->count; i += 1) {
        if (strcmp(st->events[i].id, sid) == 0) {
            return i;
        }
    }
    return -1;
}

int store_append(Store *st, const Note *note)
{
    if (st->count >= MAX_EVENTS) {
        return -1;
    }
    st->events[st->count] = *note;
    st->count += 1;
    return st->count - 1;
}

int store_insert(Store *st, int pos, const Note *note)
{
    int at;
    int i;
    if (st->count >= MAX_EVENTS) {
        return -1;
    }
    at = pos;
    if (at < 0) {
        at = 0;
    }
    if (at > st->count) {
        at = st->count;
    }
    for (i = st->count; i > at; i -= 1) {
        st->events[i] = st->events[i - 1];
    }
    st->events[at] = *note;
    st->count += 1;
    return at;
}

int store_remove(Store *st, int pos)
{
    int i;
    if (pos < 0 || pos >= st->count) {
        return 0;
    }
    for (i = pos; i + 1 < st->count; i += 1) {
        st->events[i] = st->events[i + 1];
    }
    st->count -= 1;
    st->events[st->count].id[0] = '\0';
    return 1;
}

int style_index(const char *name)
{
    int i;
    for (i = 0; i < STYLE_COUNT; i += 1) {
        if (strcmp(STYLES[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

const char *style_name(const Store *st)
{
    return STYLES[st->style_idx].name;
}

int style_tempo(const Store *st)
{
    return STYLES[st->style_idx].tempo;
}

unsigned int style_mask(const Store *st)
{
    return STYLES[st->style_idx].mask;
}
