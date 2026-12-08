#include "common.h"

static int printable(const char *value) {
    for (const char *cursor = value; *cursor != '\0'; ++cursor) {
        if ((unsigned char)*cursor < 33 || (unsigned char)*cursor > 126) {
            return 0;
        }
    }
    return 1;
}

static int identifier_char(int ch) {
    return isalnum(ch) || ch == '_' || ch == '-';
}

StatusCode dom_validate_id(const char *value) {
    size_t length = strlen(value);
    if (length < 1 || length > MAX_ID_LEN) {
        return ST_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!identifier_char((unsigned char)value[index])) {
            return ST_ARG;
        }
    }
    return ST_OK;
}

StatusCode dom_normalize_tags(const char *raw, char tags[][MAX_TAG_LEN + 1],
                              int *tag_count) {
    char buffer[MAX_DESC];
    if (strlen(raw) >= sizeof(buffer)) {
        return ST_ARG;
    }
    strcpy(buffer, raw);
    int count = 0;
    char *start = buffer;
    while (true) {
        char *comma = strchr(start, ',');
        if (comma != NULL) {
            *comma = '\0';
        }
        size_t length = strlen(start);
        if (length < 1 || length > MAX_TAG_LEN) {
            return ST_ARG;
        }
        char tag[MAX_TAG_LEN + 1];
        for (size_t index = 0; index < length; ++index) {
            int ch = (unsigned char)start[index];
            if (!identifier_char(ch)) {
                return ST_ARG;
            }
            tag[index] = (char)tolower(ch);
        }
        tag[length] = '\0';
        bool duplicate = false;
        for (int index = 0; index < count; ++index) {
            if (strcmp(tags[index], tag) == 0) {
                duplicate = true;
            }
        }
        if (!duplicate) {
            if (count >= MAX_TAGS) {
                return ST_ARG;
            }
            strcpy(tags[count], tag);
            count += 1;
        }
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    for (int left = 0; left < count; ++left) {
        for (int right = left + 1; right < count; ++right) {
            if (strcmp(tags[left], tags[right]) > 0) {
                char swap[MAX_TAG_LEN + 1];
                strcpy(swap, tags[left]);
                strcpy(tags[left], tags[right]);
                strcpy(tags[right], swap);
            }
        }
    }
    *tag_count = count;
    return ST_OK;
}

int64_t dom_score(const char *title, const char *body, const char *desc,
                  int tag_count) {
    return 3 * (int64_t)strlen(title) + 2 * (int64_t)strlen(body) +
           (int64_t)strlen(desc) + 11 * (int64_t)tag_count;
}

StatusCode dom_build_snippet(const char *id, const char *title, const char *body,
                             const char *desc,
                             const char tags[][MAX_TAG_LEN + 1], int tag_count,
                             int64_t seq, Snippet *out) {
    if (dom_validate_id(id) != ST_OK) {
        return ST_ARG;
    }
    size_t title_len = strlen(title);
    size_t body_len = strlen(body);
    size_t desc_len = strlen(desc);
    if (title_len < 1 || title_len > MAX_TITLE || !printable(title)) {
        return ST_ARG;
    }
    if (body_len < 1 || body_len > MAX_BODY || !printable(body)) {
        return ST_ARG;
    }
    if (desc_len < 1 || desc_len > MAX_DESC || !printable(desc)) {
        return ST_ARG;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->title, title);
    strcpy(out->body, body);
    strcpy(out->desc, desc);
    for (int index = 0; index < tag_count; ++index) {
        strcpy(out->tags[index], tags[index]);
    }
    out->tag_count = tag_count;
    out->seq = seq;
    out->score = dom_score(title, body, desc, tag_count);
    return ST_OK;
}

void dom_tags_text(const Snippet *item, char *out) {
    if (item->tag_count == 0) {
        strcpy(out, "-");
        return;
    }
    size_t used = 0;
    out[0] = '\0';
    for (int index = 0; index < item->tag_count; ++index) {
        if (index > 0) {
            out[used++] = ',';
            out[used] = '\0';
        }
        strcpy(out + used, item->tags[index]);
        used += strlen(item->tags[index]);
    }
}
