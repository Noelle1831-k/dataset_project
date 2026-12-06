#include "app.h"

int count_occurrences(const char *text, const char *needle) {
    int total = 0;
    const char *cursor = text;
    size_t size = strlen(needle);
    const char *hit = NULL;
    if (size == 0) {
        return 0;
    }
    while ((hit = strstr(cursor, needle)) != NULL) {
        total += 1;
        cursor = hit + size;
    }
    return total;
}

char *replace_all_text(const char *text, const char *needle, const char *replacement, int *count) {
    size_t needle_size = strlen(needle);
    size_t replacement_size = strlen(replacement);
    int hits = count_occurrences(text, needle);
    size_t capacity = strlen(text) + (size_t)hits * replacement_size + 1;
    char *output = (char *)malloc(capacity);
    char *write = output;
    const char *cursor = text;
    const char *hit = NULL;
    int total = 0;
    if (needle_size == 0) {
        *count = 0;
        return NULL;
    }
    if (output == NULL) {
        *count = 0;
        return NULL;
    }
    while ((hit = strstr(cursor, needle)) != NULL) {
        size_t before = (size_t)(hit - cursor);
        memcpy(write, cursor, before);
        write += before;
        memcpy(write, replacement, replacement_size);
        write += replacement_size;
        total += 1;
        cursor = hit + needle_size;
    }
    memcpy(write, cursor, strlen(cursor));
    write += strlen(cursor);
    *write = '\0';
    *count = total;
    return output;
}

SearchResult search_doc(const Doc *doc, const char *needle) {
    SearchResult result;
    int index = 0;
    result.total = 0;
    result.line = -1;
    result.col = -1;
    if (needle[0] == '\0') {
        return result;
    }
    while (index < doc->line_count) {
        const char *text = doc->lines[index];
        int hits = count_occurrences(text, needle);
        result.total += hits;
        if (hits > 0 && result.line < 0) {
            const char *hit = strstr(text, needle);
            result.line = index + 1;
            result.col = (int)(hit - text) + 1;
        }
        index += 1;
    }
    return result;
}
