#include "app.h"

void format_record(const DecoRecord *record, char *output) {
    snprintf(output, LINE_BUFFER, "D %s %s %s %s %d %d %d %d",
             record->id, record->asset, record->kind, record->color,
             record->x, record->y, record->scale, record->area);
}

static bool matches(const DecoRecord *record, const char *field, const char *value) {
    if (strcmp(field, "kind") == 0) {
        return strcmp(record->kind, value) == 0;
    }
    if (strcmp(field, "color") == 0) {
        return strcmp(record->color, value) == 0;
    }
    return strcmp(record->asset, value) == 0;
}

static bool record_in_box(Store *store, const DecoRecord *record, int x1, int y1, int x2, int y2) {
    Asset *asset = store_find_asset(store, record->asset);
    Deco deco;
    snprintf(deco.id, ID_BUFFER, "%s", record->id);
    snprintf(deco.asset, ID_BUFFER, "%s", record->asset);
    deco.x = record->x;
    deco.y = record->y;
    deco.scale = record->scale;
    return intersects(asset, &deco, x1, y1, x2, y2);
}

void run_query(Store *store, const Command *command, Lines *lines) {
    const char *sub = command->words[0];
    int count = 0;
    DecoRecord *records = store_records(store, &count);
    if (strcmp(sub, "list") == 0) {
        char buffer[LINE_BUFFER];
        snprintf(buffer, LINE_BUFFER, "COUNT %d", count);
        lines_push(lines, buffer);
        for (int i = 0; i < count; ++i) {
            format_record(&records[i], buffer);
            lines_push(lines, buffer);
        }
        free(records);
        return;
    }
    if (strcmp(sub, "filter") == 0) {
        const char *field = command->words[1];
        const char *value = command->words[2];
        if (strcmp(field, "kind") == 0 && !is_kind(value)) {
            lines_push(lines, "ERR KIND");
            free(records);
            return;
        }
        if (strcmp(field, "color") == 0 && !is_color(value)) {
            lines_push(lines, "ERR FORMAT");
            free(records);
            return;
        }
        if (strcmp(field, "asset") == 0 && !is_ident(value)) {
            lines_push(lines, "ERR FORMAT");
            free(records);
            return;
        }
        int matched = 0;
        for (int i = 0; i < count; ++i) {
            if (matches(&records[i], field, value)) {
                matched += 1;
            }
        }
        char buffer[LINE_BUFFER];
        snprintf(buffer, LINE_BUFFER, "COUNT %d", matched);
        lines_push(lines, buffer);
        for (int i = 0; i < count; ++i) {
            if (matches(&records[i], field, value)) {
                format_record(&records[i], buffer);
                lines_push(lines, buffer);
            }
        }
        free(records);
        return;
    }
    if (strcmp(sub, "box") == 0) {
        int matched = 0;
        for (int i = 0; i < count; ++i) {
            if (record_in_box(store, &records[i], command->nums[0], command->nums[1],
                              command->nums[2], command->nums[3])) {
                matched += 1;
            }
        }
        char buffer[LINE_BUFFER];
        snprintf(buffer, LINE_BUFFER, "COUNT %d", matched);
        lines_push(lines, buffer);
        for (int i = 0; i < count; ++i) {
            if (record_in_box(store, &records[i], command->nums[0], command->nums[1],
                              command->nums[2], command->nums[3])) {
                format_record(&records[i], buffer);
                lines_push(lines, buffer);
            }
        }
        free(records);
        return;
    }
    if (strcmp(sub, "find") == 0) {
        int found = -1;
        for (int i = 0; i < count; ++i) {
            if (strcmp(records[i].id, command->words[1]) == 0) {
                found = i;
            }
        }
        if (found < 0) {
            lines_push(lines, "ERR MISSING");
        } else {
            char buffer[LINE_BUFFER];
            format_record(&records[found], buffer);
            char line[LINE_BUFFER];
            snprintf(line, LINE_BUFFER, "DECO %s", buffer + 2);
            lines_push(lines, line);
        }
        free(records);
        return;
    }
    lines_push(lines, "ERR CMD");
    free(records);
}
