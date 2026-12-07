#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>

int split_tokens(const char *line, char tokens[][TOKEN_SIZE], int max_tokens) {
    int count = 0;
    int index = 0;
    int overflow = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        size_t used = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (used + 1 < TOKEN_SIZE) {
                tokens[count][used] = line[index];
                used += 1;
            } else {
                overflow = 1;
            }
            index += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    if (overflow) {
        return -2;
    }
    return count;
}

const char *parse_i64(const char *text, long long low, long long high,
                      long long *out) {
    if (text == NULL || text[0] == '\0') {
        return "SYNTAX";
    }
    int index = 0;
    if (text[index] == '+' || text[index] == '-') {
        index += 1;
    }
    if (!isdigit((unsigned char)text[index])) {
        return "SYNTAX";
    }
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return "SYNTAX";
        }
        index += 1;
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return "RANGE";
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

const char *parse_id(const char *text, char out[ID_SIZE]) {
    if (text == NULL || text[0] == '\0') {
        return "SYNTAX";
    }
    size_t length = strlen(text);
    if (length >= ID_SIZE) {
        return "SYNTAX";
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') {
            return "SYNTAX";
        }
    }
    memcpy(out, text, length + 1);
    return NULL;
}

const char *parse_env_args(char tokens[][TOKEN_SIZE], int count, EnvArgs *args) {
    if (count != 5) {
        return "SYNTAX";
    }
    const char *error = parse_id(tokens[0], args->env_id);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[1], 1, 1000000, &args->width);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[2], 1, 1000000, &args->height);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[3], -1000, 1000, &args->gravity);
    if (error != NULL) {
        return error;
    }
    return parse_i64(tokens[4], 0, 10000, &args->friction);
}

const char *parse_body_args(char tokens[][TOKEN_SIZE], int count,
                            const Environment *env, BodyArgs *args) {
    if (count != 7) {
        return "SYNTAX";
    }
    const char *error = parse_id(tokens[1], args->body_id);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[2], 1, 1000, &args->mass);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[3], 0, env->width, &args->x);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[4], 0, env->height, &args->y);
    if (error != NULL) {
        return error;
    }
    error = parse_i64(tokens[5], -100000, 100000, &args->vx);
    if (error != NULL) {
        return error;
    }
    return parse_i64(tokens[6], -100000, 100000, &args->vy);
}

static int buffer_reserve(TextBuffer *buffer, size_t extra) {
    if (buffer->length + extra + 1 <= buffer->capacity) {
        return 0;
    }
    size_t needed = buffer->length + extra + 1;
    size_t capacity = buffer->capacity == 0 ? 128 : buffer->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    char *data = (char *)realloc(buffer->data, capacity);
    if (data == NULL) {
        return 1;
    }
    buffer->data = data;
    buffer->capacity = capacity;
    return 0;
}

void buffer_init(TextBuffer *buffer) {
    buffer->data = NULL;
    buffer->length = 0;
    buffer->capacity = 0;
}

void buffer_free(TextBuffer *buffer) {
    free(buffer->data);
    buffer->data = NULL;
    buffer->length = 0;
    buffer->capacity = 0;
}

void buffer_line(TextBuffer *buffer, const char *format, ...) {
    va_list args;
    va_start(args, format);
    va_list copy;
    va_copy(copy, args);
    int needed = vsnprintf(NULL, 0, format, copy);
    va_end(copy);
    if (needed < 0) {
        va_end(args);
        return;
    }
    size_t extra = (size_t)needed + 1;
    if (buffer_reserve(buffer, extra) != 0) {
        va_end(args);
        return;
    }
    vsnprintf(buffer->data + buffer->length, extra, format, args);
    buffer->length += (size_t)needed;
    buffer->data[buffer->length] = '\n';
    buffer->length += 1;
    buffer->data[buffer->length] = '\0';
    va_end(args);
}
