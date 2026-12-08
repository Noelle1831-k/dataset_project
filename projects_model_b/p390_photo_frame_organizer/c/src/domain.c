#include "common.h"

bool dom_id_valid(const char *text) {
    if (strlen(text) == 0 || strlen(text) > FRAME_ID_MAX) return false;
    for (size_t index = 0; text[index] != '\0'; ++index) {
        char character = text[index];
        if (!isalnum((unsigned char)character) && character != '_' && character != '-') {
            return false;
        }
    }
    return isalnum((unsigned char)text[0]) != 0;
}

bool dom_status_valid(const char *text) {
    return strcmp(text, "active") == 0 || strcmp(text, "retired") == 0;
}

int64_t dom_area(const Frame *frame) {
    return frame->width * frame->height;
}

static StatusCode dom_tags(const char *raw, Frame *frame) {
    frame->tag_count = 0;
    if (raw[0] == '\0') return ST_OK;
    size_t start = 0;
    while (true) {
        const char *comma = strchr(raw + start, ',');
        size_t length = comma == NULL ? strlen(raw + start) : (size_t)(comma - (raw + start));
        char tag[FRAME_TAG_LEN + 1];
        if (length > FRAME_TAG_LEN || length == 0) return ST_BAD_ARG;
        for (size_t index = 0; index < length; ++index) {
            char character = raw[start + index];
            if (!isalnum((unsigned char)character) && character != '_' && character != '-') {
                return ST_BAD_ARG;
            }
        }
        snprintf(tag, sizeof(tag), "%.*s", (int)length, raw + start);
        bool duplicate = false;
        for (int index = 0; index < frame->tag_count; ++index) {
            if (strcmp(frame->tags[index], tag) == 0) duplicate = true;
        }
        if (!duplicate) {
            if (frame->tag_count >= FRAME_TAG_MAX) return ST_BAD_ARG;
            snprintf(frame->tags[frame->tag_count], FRAME_TAG_LEN + 1, "%s", tag);
            frame->tag_count += 1;
        }
        if (comma == NULL) break;
        start += length + 1;
    }
    for (int left = 0; left < frame->tag_count; ++left) {
        for (int right = left + 1; right < frame->tag_count; ++right) {
            if (strcmp(frame->tags[left], frame->tags[right]) > 0) {
                char swap[FRAME_TAG_LEN + 1];
                snprintf(swap, sizeof(swap), "%s", frame->tags[left]);
                snprintf(frame->tags[left], FRAME_TAG_LEN + 1, "%s", frame->tags[right]);
                snprintf(frame->tags[right], FRAME_TAG_LEN + 1, "%s", swap);
            }
        }
    }
    return ST_OK;
}

StatusCode dom_build_frame(const PairList *pairs, Frame *frame) {
    const char *required[] = {"id", "name", "theme", "width", "height", "rating"};
    for (int index = 0; index < 6; ++index) {
        if (!lex_pair_has(pairs, required[index])) return ST_BAD_ARG;
    }
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->keys[index];
        bool known = strcmp(key, "id") == 0 || strcmp(key, "name") == 0 ||
            strcmp(key, "theme") == 0 || strcmp(key, "width") == 0 ||
            strcmp(key, "height") == 0 || strcmp(key, "rating") == 0 ||
            strcmp(key, "status") == 0 || strcmp(key, "tags") == 0;
        if (!known) return ST_BAD_ARG;
    }
    memset(frame, 0, sizeof(Frame));
    if (!dom_id_valid(lex_pair_get(pairs, "id"))) return ST_BAD_ARG;
    snprintf(frame->id, sizeof(frame->id), "%s", lex_pair_get(pairs, "id"));
    if (lex_decode_token(lex_pair_get(pairs, "name"), FRAME_NAME_MAX, frame->name,
                         sizeof(frame->name)) != ST_OK) return ST_BAD_ARG;
    if (lex_decode_token(lex_pair_get(pairs, "theme"), FRAME_THEME_MAX, frame->theme,
                         sizeof(frame->theme)) != ST_OK) return ST_BAD_ARG;
    if (lex_decode_int(lex_pair_get(pairs, "width"), 1, 2000, &frame->width) != ST_OK ||
        lex_decode_int(lex_pair_get(pairs, "height"), 1, 2000, &frame->height) != ST_OK ||
        lex_decode_int(lex_pair_get(pairs, "rating"), 0, 100, &frame->rating) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *status = lex_pair_get(pairs, "status");
    snprintf(frame->status, sizeof(frame->status), "%s", status == NULL ? "active" : status);
    if (!dom_status_valid(frame->status)) return ST_BAD_ARG;
    const char *raw_tags = lex_pair_get(pairs, "tags");
    return dom_tags(raw_tags == NULL ? "" : raw_tags, frame);
}

StatusCode dom_apply_update(const Frame *frame, const PairList *pairs, Frame *changed) {
    if (!lex_pair_has(pairs, "id")) return ST_BAD_ARG;
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->keys[index];
        bool known = strcmp(key, "id") == 0 || strcmp(key, "name") == 0 ||
            strcmp(key, "theme") == 0 || strcmp(key, "width") == 0 ||
            strcmp(key, "height") == 0 || strcmp(key, "rating") == 0 ||
            strcmp(key, "status") == 0 || strcmp(key, "tags") == 0;
        if (!known) return ST_BAD_ARG;
    }
    if (pairs->count == 1) return ST_BAD_ARG;
    *changed = *frame;
    const char *value = lex_pair_get(pairs, "name");
    if (value != NULL && lex_decode_token(value, FRAME_NAME_MAX, changed->name,
                                          sizeof(changed->name)) != ST_OK) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "theme");
    if (value != NULL && lex_decode_token(value, FRAME_THEME_MAX, changed->theme,
                                          sizeof(changed->theme)) != ST_OK) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "width");
    if (value != NULL && lex_decode_int(value, 1, 2000, &changed->width) != ST_OK) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "height");
    if (value != NULL && lex_decode_int(value, 1, 2000, &changed->height) != ST_OK) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "rating");
    if (value != NULL && lex_decode_int(value, 0, 100, &changed->rating) != ST_OK) return ST_BAD_ARG;
    value = lex_pair_get(pairs, "status");
    if (value != NULL) {
        snprintf(changed->status, sizeof(changed->status), "%s", value);
        if (!dom_status_valid(changed->status)) return ST_BAD_ARG;
    }
    value = lex_pair_get(pairs, "tags");
    if (value != NULL) return dom_tags(value, changed);
    return ST_OK;
}

bool dom_record(const Frame *frame, char *out, size_t capacity) {
    char tags[FRAME_TAG_MAX * (FRAME_TAG_LEN + 1) + 1];
    size_t used = 0;
    tags[0] = '\0';
    for (int index = 0; index < frame->tag_count; ++index) {
        if (index != 0 && used < sizeof(tags) - 1) tags[used++] = ',';
        size_t length = strlen(frame->tags[index]);
        if (used + length >= sizeof(tags)) return false;
        memcpy(tags + used, frame->tags[index], length);
        used += length;
        tags[used] = '\0';
    }
    int written = snprintf(out, capacity,
        "FRAME id=%s name=%s theme=%s width=%" PRId64 " height=%" PRId64
        " rating=%" PRId64 " status=%s tags=%s",
        frame->id, frame->name, frame->theme, frame->width, frame->height,
        frame->rating, frame->status, tags);
    return written >= 0 && (size_t)written < capacity;
}
