#include "common.h"

static void copy_text(char *target, size_t capacity, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = source[index];
        index += 1;
    }
    target[index] = '\0';
}

int dom_lang_index(const char *lang) {
    if (strcmp(lang, "py") == 0) return 0;
    if (strcmp(lang, "js") == 0) return 1;
    if (strcmp(lang, "cpp") == 0) return 2;
    if (strcmp(lang, "c") == 0) return 3;
    return -1;
}

void dom_clone(const Document *source, Document *target) {
    copy_text(target->ident, sizeof(target->ident), source->ident);
    copy_text(target->lang, sizeof(target->lang), source->lang);
    target->indent = source->indent;
    copy_text(target->code, sizeof(target->code), source->code);
    target->revision = source->revision;
    copy_text(target->status, sizeof(target->status), source->status);
    target->score = source->score;
    target->lines = source->lines;
    target->depth = source->depth;
    copy_text(target->grade, sizeof(target->grade), source->grade);
}

const char *dom_classify(int score) {
    if (score >= 80) return "CLEAN";
    if (score >= 50) return "WARN";
    return "COMPLEX";
}

static StatusCode validate(const Document *document) {
    if (document->ident[0] == '\0' || strlen(document->ident) > MAX_ID) {
        return ST_BAD_ARG;
    }
    if (dom_lang_index(document->lang) < 0 || document->indent < 2 || document->indent > 8) {
        return ST_BAD_ARG;
    }
    if (document->code[0] == '\0' || strlen(document->code) > MAX_CODE) {
        return ST_BAD_ARG;
    }
    if (document->revision < 1) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_build(const char *ident, const char *lang, int indent,
                     const char *code, Document *out) {
    memset(out, 0, sizeof(*out));
    copy_text(out->ident, sizeof(out->ident), ident);
    copy_text(out->lang, sizeof(out->lang), lang);
    out->indent = indent;
    copy_text(out->code, sizeof(out->code), code);
    out->revision = 1;
    copy_text(out->status, sizeof(out->status), "RAW");
    out->score = 0;
    out->lines = 0;
    out->depth = 0;
    copy_text(out->grade, sizeof(out->grade), "RAW");
    return validate(out);
}

StatusCode dom_update(const Document *current, const char *new_code,
                      const int *new_indent, Document *out) {
    dom_clone(current, out);
    if (new_code != NULL) {
        copy_text(out->code, sizeof(out->code), new_code);
    }
    if (new_indent != NULL) {
        out->indent = *new_indent;
    }
    if (out->indent < 2 || out->indent > 8 || out->code[0] == '\0' ||
        strlen(out->code) > MAX_CODE) {
        return ST_BAD_ARG;
    }
    out->revision += 1;
    copy_text(out->status, sizeof(out->status), "RAW");
    out->score = 0;
    out->lines = 0;
    out->depth = 0;
    copy_text(out->grade, sizeof(out->grade), "RAW");
    return validate(out);
}
