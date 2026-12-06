#include "app.h"

static char *copy_string(const char *text) {
    size_t size = strlen(text) + 1;
    char *copy = (char *)malloc(size);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, size);
    return copy;
}

void doc_zero(Doc *doc) {
    doc->doc_id = 0;
    doc->title = NULL;
    doc->lines = NULL;
    doc->line_count = 0;
    doc->line_cap = 0;
}

int doc_init(Doc *doc, int doc_id, const char *title) {
    doc_zero(doc);
    doc->title = copy_string(title);
    if (doc->title == NULL) {
        return 0;
    }
    doc->doc_id = doc_id;
    return 1;
}

void doc_free(Doc *doc) {
    int index = 0;
    if (doc->title != NULL) {
        free(doc->title);
    }
    while (index < doc->line_count) {
        free(doc->lines[index]);
        index += 1;
    }
    free(doc->lines);
    doc_zero(doc);
}

int doc_clone(Doc *dst, const Doc *src) {
    int index = 0;
    doc_zero(dst);
    if (!doc_init(dst, src->doc_id, src->title)) {
        return 0;
    }
    if (src->line_count > 0) {
        dst->lines = (char **)malloc(sizeof(char *) * (size_t)src->line_count);
        if (dst->lines == NULL) {
            doc_free(dst);
            return 0;
        }
        dst->line_cap = src->line_count;
        while (index < src->line_count) {
            dst->lines[index] = copy_string(src->lines[index]);
            if (dst->lines[index] == NULL) {
                doc_free(dst);
                return 0;
            }
            index += 1;
            dst->line_count += 1;
        }
    }
    return 1;
}

static int ensure_line_cap(Doc *doc, int wanted) {
    int next = doc->line_cap == 0 ? 4 : doc->line_cap;
    char **grown = NULL;
    if (wanted <= doc->line_cap) {
        return 1;
    }
    while (next < wanted) {
        next *= 2;
    }
    grown = (char **)realloc(doc->lines, sizeof(char *) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    doc->lines = grown;
    doc->line_cap = next;
    return 1;
}

int doc_write_line(Doc *doc, int pos, const char *text) {
    char *copy = copy_string(text);
    if (copy == NULL) {
        return doc->line_count;
    }
    if (pos < doc->line_count) {
        free(doc->lines[pos]);
        doc->lines[pos] = copy;
        return doc->line_count;
    }
    if (!ensure_line_cap(doc, doc->line_count + 1)) {
        free(copy);
        return doc->line_count;
    }
    doc->lines[doc->line_count] = copy;
    doc->line_count += 1;
    return doc->line_count;
}

int doc_delete_line(Doc *doc, int pos) {
    int index = pos;
    free(doc->lines[pos]);
    while (index + 1 < doc->line_count) {
        doc->lines[index] = doc->lines[index + 1];
        index += 1;
    }
    doc->line_count -= 1;
    return doc->line_count;
}

void workspace_init(Workspace *workspace) {
    workspace->docs = NULL;
    workspace->count = 0;
    workspace->cap = 0;
}

void workspace_free(Workspace *workspace) {
    int index = 0;
    while (index < workspace->count) {
        doc_free(&workspace->docs[index]);
        index += 1;
    }
    free(workspace->docs);
    workspace->docs = NULL;
    workspace->count = 0;
    workspace->cap = 0;
}

Doc *workspace_find(Workspace *workspace, int doc_id) {
    int index = 0;
    while (index < workspace->count) {
        if (workspace->docs[index].doc_id == doc_id) {
            return &workspace->docs[index];
        }
        index += 1;
    }
    return NULL;
}

static int ensure_doc_cap(Workspace *workspace, int wanted) {
    int next = workspace->cap == 0 ? 4 : workspace->cap;
    Doc *grown = NULL;
    if (wanted <= workspace->cap) {
        return 1;
    }
    while (next < wanted) {
        next *= 2;
    }
    grown = (Doc *)realloc(workspace->docs, sizeof(Doc) * (size_t)next);
    if (grown == NULL) {
        return 0;
    }
    workspace->docs = grown;
    workspace->cap = next;
    return 1;
}

int workspace_put_clone(Workspace *workspace, const Doc *doc) {
    Doc *current = workspace_find(workspace, doc->doc_id);
    if (current != NULL) {
        doc_free(current);
        return doc_clone(current, doc);
    }
    if (!ensure_doc_cap(workspace, workspace->count + 1)) {
        return 0;
    }
    if (!doc_clone(&workspace->docs[workspace->count], doc)) {
        return 0;
    }
    workspace->count += 1;
    return 1;
}

int workspace_remove(Workspace *workspace, int doc_id) {
    int index = 0;
    while (index < workspace->count) {
        if (workspace->docs[index].doc_id == doc_id) {
            doc_free(&workspace->docs[index]);
            while (index + 1 < workspace->count) {
                workspace->docs[index] = workspace->docs[index + 1];
                index += 1;
            }
            workspace->count -= 1;
            return 1;
        }
        index += 1;
    }
    return 0;
}
