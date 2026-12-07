#include "common.h"

char g_error_code[16] = "";

void err_set(const char *code) {
    size_t length = strlen(code);
    if (length > 15) {
        length = 15;
    }
    memcpy(g_error_code, code, length);
    g_error_code[length] = '\0';
}

bool dom_is_color(const char *value) {
    return strcmp(value, "amber") == 0 || strcmp(value, "blue") == 0 ||
           strcmp(value, "green") == 0 || strcmp(value, "rose") == 0 ||
           strcmp(value, "slate") == 0 || strcmp(value, "violet") == 0;
}

bool dom_is_sort_field(const char *value) {
    return strcmp(value, "id") == 0 || strcmp(value, "title") == 0 ||
           strcmp(value, "words") == 0 || strcmp(value, "priority") == 0 ||
           strcmp(value, "score") == 0 || strcmp(value, "out") == 0 ||
           strcmp(value, "in") == 0;
}

StatusCode dom_make_note(const char *ident, const char *title, const char *color,
                         int priority, int words, int sequence, Note *output) {
    if (!dom_is_color(color)) {
        err_set("BAD_VALUE");
        return ST_BAD_ARG;
    }
    if (priority < 1 || priority > 5 || words < 0 || words > 100000) {
        err_set("BAD_VALUE");
        return ST_BAD_ARG;
    }
    memset(output, 0, sizeof(Note));
    memcpy(output->id, ident, strlen(ident) + 1);
    memcpy(output->title, title, strlen(title) + 1);
    memcpy(output->color, color, strlen(color) + 1);
    output->priority = priority;
    output->words = words;
    output->sequence = sequence;
    output->active = 1;
    return ST_OK;
}

int64_t dom_score(const Note *note, int outgoing, int incoming) {
    return (int64_t)note->words + 200LL * note->priority + 25LL * outgoing + 10LL * incoming;
}
