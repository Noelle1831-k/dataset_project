#include "common.h"

typedef struct {
    int has_title;
    int has_color;
    int has_priority;
    int has_words;
    char title[64];
    char color[64];
    char priority[64];
    char words[64];
} NoteFields;

static int parse_fields(Token args[], int argc, NoteFields *fields, int required) {
    memset(fields, 0, sizeof(NoteFields));
    for (int index = 0; index < argc; index += 1) {
        char key[20];
        char value[64];
        if (!lex_split_pair(args[index], key, value)) {
            return 0;
        }
        if (strcmp(key, "title") == 0 && !fields->has_title) {
            fields->has_title = 1;
            memcpy(fields->title, value, strlen(value) + 1);
        } else if (strcmp(key, "color") == 0 && !fields->has_color) {
            fields->has_color = 1;
            memcpy(fields->color, value, strlen(value) + 1);
        } else if (strcmp(key, "priority") == 0 && !fields->has_priority) {
            fields->has_priority = 1;
            memcpy(fields->priority, value, strlen(value) + 1);
        } else if (strcmp(key, "words") == 0 && !fields->has_words) {
            fields->has_words = 1;
            memcpy(fields->words, value, strlen(value) + 1);
        } else {
            err_set("BAD_FIELD");
            return 0;
        }
    }
    if (required && (!fields->has_title || !fields->has_color ||
                     !fields->has_priority || !fields->has_words)) {
        err_set("MISSING_ARGS");
        return 0;
    }
    return 1;
}

void ops_init(Operations *ops) {
    memset(ops, 0, sizeof(Operations));
    ops->sequence = 0;
}

static void ops_commit(Operations *ops) {
    jrn_record(&ops->journal, &ops->registry);
    ops->sequence += 1;
}

StatusCode ops_create(Operations *ops, Token args[], int argc, Output *output) {
    if (argc < 5) {
        err_set("MISSING_ARGS");
        return ST_BAD_ARG;
    }
    char ident[25];
    char title[49];
    char color[16];
    NoteFields fields;
    long long priority_value = 0;
    long long words_value = 0;
    if (!lex_parse_id(args[0], ident)) return ST_BAD_ARG;
    if (!parse_fields(args + 1, argc - 1, &fields, 1)) return ST_BAD_ARG;
    if (!lex_parse_text(fields.title, title, "BAD_VALUE")) return ST_BAD_ARG;
    if (strlen(fields.color) > 15 || !dom_is_color(fields.color)) {
        err_set("BAD_VALUE");
        return ST_BAD_ARG;
    }
    memcpy(color, fields.color, strlen(fields.color) + 1);
    if (!lex_parse_int(fields.priority, 1, 5, &priority_value)) return ST_BAD_ARG;
    if (!lex_parse_int(fields.words, 0, 100000, &words_value)) return ST_BAD_ARG;
    if (reg_find_any(&ops->registry, ident) != NULL) {
        err_set("EXISTS");
        return ST_BAD_ARG;
    }
    Note note;
    if (dom_make_note(ident, title, color, (int)priority_value, (int)words_value,
                      ops->sequence, &note) != ST_OK) {
        return ST_BAD_ARG;
    }
    ops_commit(ops);
    reg_add(&ops->registry, &note);
    snprintf(output->lines[0].text, LINE_CAP, "OK CREATE %s", ident);
    output->count = 1;
    return ST_OK;
}

StatusCode ops_update(Operations *ops, Token args[], int argc, Output *output) {
    if (argc < 2) {
        err_set("MISSING_ARGS");
        return ST_BAD_ARG;
    }
    char ident[25];
    NoteFields fields;
    if (!lex_parse_id(args[0], ident)) return ST_BAD_ARG;
    if (!parse_fields(args + 1, argc - 1, &fields, 0)) return ST_BAD_ARG;
    Note *note = reg_find_active(&ops->registry, ident);
    if (note == NULL) {
        err_set("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (!fields.has_title && !fields.has_color && !fields.has_priority && !fields.has_words) {
        err_set("MISSING_ARGS");
        return ST_BAD_ARG;
    }
    char title[49];
    char color[16];
    int priority = note->priority;
    int words = note->words;
    memcpy(title, note->title, strlen(note->title) + 1);
    memcpy(color, note->color, strlen(note->color) + 1);
    if (fields.has_title && !lex_parse_text(fields.title, title, "BAD_VALUE")) return ST_BAD_ARG;
    if (fields.has_color) {
        if (strlen(fields.color) > 15 || !dom_is_color(fields.color)) {
            err_set("BAD_VALUE");
            return ST_BAD_ARG;
        }
        memcpy(color, fields.color, strlen(fields.color) + 1);
    }
    if (fields.has_priority) {
        long long value = 0;
        if (!lex_parse_int(fields.priority, 1, 5, &value)) return ST_BAD_ARG;
        priority = (int)value;
    }
    if (fields.has_words) {
        long long value = 0;
        if (!lex_parse_int(fields.words, 0, 100000, &value)) return ST_BAD_ARG;
        words = (int)value;
    }
    ops_commit(ops);
    memcpy(note->title, title, strlen(title) + 1);
    memcpy(note->color, color, strlen(color) + 1);
    note->priority = priority;
    note->words = words;
    snprintf(output->lines[0].text, LINE_CAP, "OK UPDATE %s", ident);
    output->count = 1;
    return ST_OK;
}

StatusCode ops_remove(Operations *ops, Token args[], int argc, Output *output) {
    if (argc != 1) {
        err_set("MISSING_ARGS");
        return ST_BAD_ARG;
    }
    char ident[25];
    if (!lex_parse_id(args[0], ident)) return ST_BAD_ARG;
    Note *note = reg_find_active(&ops->registry, ident);
    if (note == NULL) {
        err_set("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    ops_commit(ops);
    note->active = 0;
    snprintf(output->lines[0].text, LINE_CAP, "OK REMOVE %s", ident);
    output->count = 1;
    return ST_OK;
}

StatusCode ops_link(Operations *ops, Token args[], int argc, Output *output) {
    if (argc != 2) {
        err_set("MISSING_ARGS");
        return ST_BAD_ARG;
    }
    char source[25];
    char target[25];
    if (!lex_parse_id(args[0], source) || !lex_parse_id(args[1], target)) return ST_BAD_ARG;
    if (strcmp(source, target) == 0) {
        err_set("SELF_LINK");
        return ST_BAD_ARG;
    }
    if (reg_find_active(&ops->registry, source) == NULL ||
        reg_find_active(&ops->registry, target) == NULL) {
        err_set("NOT_FOUND");
        return ST_NOT_FOUND;
    }
    if (reg_has_link(&ops->registry, source, target)) {
        err_set("LINK_EXISTS");
        return ST_BAD_ARG;
    }
    ops_commit(ops);
    reg_add_link(&ops->registry, source, target);
    snprintf(output->lines[0].text, LINE_CAP, "OK LINK %s %s", source, target);
    output->count = 1;
    return ST_OK;
}

StatusCode ops_rollback(Operations *ops, Token args[], int argc, Output *output) {
    if (argc != 1) {
        err_set("MISSING_ARGS");
        return ST_BAD_ARG;
    }
    long long value = 0;
    if (!lex_parse_int(args[0], 0, 1000000, &value)) return ST_BAD_ARG;
    int count = (int)value;
    Registry restored;
    int changed = 0;
    if (jrn_rollback(&ops->journal, count, &restored, &changed) != ST_OK) return ST_BAD_ARG;
    if (changed) {
        ops->registry = restored;
    }
    snprintf(output->lines[0].text, LINE_CAP, "OK ROLLBACK %d", count);
    output->count = 1;
    return ST_OK;
}
