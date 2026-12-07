#include "common.h"

MediaFile dom_clone(const MediaFile *source) {
    MediaFile copy;
    dom_clone_into(&copy, source);
    return copy;
}

void dom_clone_into(MediaFile *target, const MediaFile *source) {
    memcpy(target, source, sizeof(MediaFile));
}

NameParts dom_split_name(const char *name) {
    NameParts parts;
    memset(&parts, 0, sizeof(parts));
    const char *dot = strrchr(name, '.');
    if (dot == NULL || dot == name) {
        return parts;
    }
    size_t stem_length = (size_t)(dot - name);
    size_t ext_length = strlen(dot + 1);
    if (stem_length == 0 || stem_length > MAX_STEM || ext_length == 0 ||
        ext_length > MAX_EXT) {
        return parts;
    }
    if (!lex_chars_ok(dot + 1, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789")) {
        return parts;
    }
    memcpy(parts.stem, name, stem_length);
    parts.stem[stem_length] = '\0';
    memcpy(parts.ext, dot + 1, ext_length + 1);
    parts.ok = true;
    return parts;
}

bool dom_valid_name(const char *name) {
    if (name == NULL || *name == '\0' || strlen(name) > MAX_NAME ||
        !lex_chars_ok(name, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
        return false;
    }
    NameParts parts = dom_split_name(name);
    return parts.ok;
}

StatusCode dom_build_record(MediaFile *record, const char *id, const char *name,
                            const char *kind, int64_t size, const char *folder) {
    if (id == NULL || strlen(id) > MAX_ID ||
        !lex_chars_ok(id, "abcdefghijklmnopqrstuvwxyz0123456789_")) {
        return ST_VALUE;
    }
    if (!dom_valid_name(name) || strlen(name) > MAX_NAME) {
        return ST_VALUE;
    }
    if (strcmp(kind, "audio") != 0 && strcmp(kind, "image") != 0 &&
        strcmp(kind, "video") != 0) {
        return ST_VALUE;
    }
    if (size < 0 || size > INT64_C(1000000000)) {
        return ST_VALUE;
    }
    if (folder == NULL || *folder == '\0' || strlen(folder) > MAX_FOLDER ||
        strcmp(folder, "all") == 0 ||
        !lex_chars_ok(folder, "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-")) {
        return ST_VALUE;
    }
    memset(record, 0, sizeof(MediaFile));
    strcpy(record->id, id);
    strcpy(record->name, name);
    strcpy(record->kind, kind);
    record->size = size;
    strcpy(record->folder, folder);
    return ST_OK;
}

FieldValue dom_decode_field(const char *field, const char *raw) {
    FieldValue value;
    memset(&value, 0, sizeof(value));
    if (strcmp(field, "name") == 0) {
        if (!dom_valid_name(raw)) {
            value.status = ST_VALUE;
        } else {
            strcpy(value.text, raw);
        }
    } else if (strcmp(field, "kind") == 0) {
        const char *allowed[] = {"audio", "image", "video"};
        value.status = lex_parse_enum(raw, allowed, 3, value.text, sizeof(value.text));
    } else if (strcmp(field, "size") == 0) {
        value.status = lex_parse_size(raw, &value.number);
        if (value.status == ST_OK) {
            snprintf(value.text, sizeof(value.text), "%" PRId64, value.number);
        }
    } else if (strcmp(field, "folder") == 0) {
        value.status = lex_parse_folder(raw, value.text, sizeof(value.text));
    } else {
        value.status = ST_ARG;
    }
    return value;
}

void dom_assign_field(MediaFile *record, const char *field, const FieldValue *value) {
    if (strcmp(field, "name") == 0) {
        strcpy(record->name, value->text);
    } else if (strcmp(field, "kind") == 0) {
        strcpy(record->kind, value->text);
    } else if (strcmp(field, "size") == 0) {
        record->size = value->number;
    } else {
        strcpy(record->folder, value->text);
    }
}
