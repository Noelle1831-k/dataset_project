#include "app.h"

Status command_open(Workspace *workspace, History *history, int doc_id, const char *title) {
    Doc doc;
    if (doc_id <= 0) {
        return STATUS_ID;
    }
    if (workspace_find(workspace, doc_id) != NULL) {
        return STATUS_EXISTS;
    }
    if (!history_record(history, workspace, doc_id)) {
        return STATUS_ARG;
    }
    if (!doc_init(&doc, doc_id, title)) {
        return STATUS_ARG;
    }
    if (!workspace_put_clone(workspace, &doc)) {
        doc_free(&doc);
        return STATUS_ARG;
    }
    doc_free(&doc);
    return STATUS_OK;
}

Status command_write(Workspace *workspace, History *history, int doc_id, int pos, const char *text, int *new_count) {
    Doc *doc = workspace_find(workspace, doc_id);
    if (doc == NULL) {
        return STATUS_NOENT;
    }
    if (pos > doc->line_count) {
        return STATUS_RANGE;
    }
    if (!history_record(history, workspace, doc_id)) {
        return STATUS_ARG;
    }
    *new_count = doc_write_line(doc, pos, text);
    return STATUS_OK;
}

Status command_erase(Workspace *workspace, History *history, int doc_id, int pos, int *new_count) {
    Doc *doc = workspace_find(workspace, doc_id);
    if (doc == NULL) {
        return STATUS_NOENT;
    }
    if (pos >= doc->line_count) {
        return STATUS_RANGE;
    }
    if (!history_record(history, workspace, doc_id)) {
        return STATUS_ARG;
    }
    *new_count = doc_delete_line(doc, pos);
    return STATUS_OK;
}

Status command_replace(Workspace *workspace, History *history, int doc_id, int start, int end, const char *needle, const char *replacement, int *replaced) {
    Doc *doc = workspace_find(workspace, doc_id);
    int index = start;
    int total = 0;
    if (doc == NULL) {
        return STATUS_NOENT;
    }
    if (start > end || end >= doc->line_count) {
        return STATUS_RANGE;
    }
    if (needle[0] == '\0') {
        return STATUS_EMPTY;
    }
    if (!history_record(history, workspace, doc_id)) {
        return STATUS_ARG;
    }
    while (index <= end) {
        int hits = 0;
        char *changed = replace_all_text(doc->lines[index], needle, replacement, &hits);
        if (changed == NULL) {
            *replaced = total;
            return STATUS_ARG;
        }
        free(doc->lines[index]);
        doc->lines[index] = changed;
        total += hits;
        index += 1;
    }
    *replaced = total;
    return STATUS_OK;
}
