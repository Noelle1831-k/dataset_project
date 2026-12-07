#include "common.h"

bool dom_fields_ok(const char *notebook, const char *title, const char *body,
                   int priority)
{
    return strlen(notebook) <= MAX_NOTEBOOK_LEN &&
           strlen(title) <= MAX_TITLE_LEN &&
           strlen(body) <= MAX_BODY_LEN &&
           priority >= 0 && priority <= 100;
}

StatusCode dom_make_note(int64_t id, const char *notebook, const char *title,
                         const char *body, int priority, Note *out)
{
    if (id < 1 || id > 99999999LL) {
        return ST_RANGE;
    }
    if (strcmp(notebook, "*") == 0 ||
        !dom_fields_ok(notebook, title, body, priority)) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    out->id = id;
    strcpy(out->notebook, notebook);
    strcpy(out->title, title);
    strcpy(out->body, body);
    out->priority = priority;
    out->rev = 1;
    return ST_OK;
}

StatusCode dom_edited_note(const Note *previous, const char *title,
                           const char *body, int priority, Note *out)
{
    if (!dom_fields_ok(previous->notebook, title, body, priority)) {
        return ST_BAD_ARG;
    }
    *out = *previous;
    strcpy(out->title, title);
    strcpy(out->body, body);
    out->priority = priority;
    out->rev = previous->rev + 1;
    return ST_OK;
}

void dom_cipher_body(const char *body, char *rendered, size_t cap)
{
    size_t used = 0;
    for (size_t i = 0; body[i] != '\0' && used + 1 < cap; ++i) {
        unsigned char code = (unsigned char)body[i];
        unsigned char shifted = code;
        if (code >= 'a' && code <= 'z') {
            shifted = (unsigned char)((code - 97 + 13) % 26 + 97);
        } else if (code >= 'A' && code <= 'Z') {
            shifted = (unsigned char)((code - 65 + 13) % 26 + 65);
        } else if (code >= '0' && code <= '9') {
            shifted = (unsigned char)((code - 48 + 5) % 10 + 48);
        }
        rendered[used] = (char)shifted;
        ++used;
    }
    rendered[used] = '\0';
}

int64_t dom_cipher_checksum(const char *body)
{
    char rendered[MAX_BODY_LEN + 1];
    dom_cipher_body(body, rendered, sizeof(rendered));
    int64_t total = 0;
    for (size_t i = 0; rendered[i] != '\0'; ++i) {
        total += (unsigned char)rendered[i];
    }
    return total;
}

bool dom_parse_sort(const char *token, SortMode *out)
{
    if (strcmp(token, "id") == 0) {
        *out = SORT_ID;
        return true;
    }
    if (strcmp(token, "priority") == 0) {
        *out = SORT_PRIORITY;
        return true;
    }
    if (strcmp(token, "title") == 0) {
        *out = SORT_TITLE;
        return true;
    }
    return false;
}
