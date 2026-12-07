#include "app.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

void cmd_add(State *state, char **args, int argc) {
    if (argc != 6) {
        fail("SYNTAX");
        return;
    }
    const char *note_id = args[0];
    const char *title = args[1];
    if (!valid_id(note_id)) {
        fail("ID");
        return;
    }
    if (!valid_title(title)) {
        fail("TITLE");
        return;
    }
    int tmpl = enum_index(args[2], TEMPLATE_NAMES, TEMPLATE_COUNT);
    if (tmpl < 0) {
        fail("TEMPLATE");
        return;
    }
    int color = enum_index(args[3], COLOR_NAMES, COLOR_COUNT);
    if (color < 0) {
        fail("COLOR");
        return;
    }
    int font = enum_index(args[4], FONT_NAMES, FONT_COUNT);
    if (font < 0) {
        fail("FONT");
        return;
    }
    int priority = 0;
    if (!parse_int(args[5], 1, 100, &priority)) {
        fail("PRIORITY");
        return;
    }
    if (has_note(state, note_id)) {
        fail("DUP");
        return;
    }
    Note note;
    memset(&note, 0, sizeof(note));
    note.alive = true;
    snprintf(note.id, sizeof(note.id), "%s", note_id);
    snprintf(note.title, sizeof(note.title), "%s", title);
    note.tmpl = tmpl;
    note.color = color;
    note.font = font;
    note.priority = priority;
    HistEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.act = ACT_ADD;
    snprintf(entry.id, sizeof(entry.id), "%s", note_id);
    history_record(state, &entry);
    add_note_raw(state, &note);
    printf("OK ADD %s\n", note_id);
}

void cmd_edit(State *state, char **args, int argc) {
    if (argc != 3) {
        fail("SYNTAX");
        return;
    }
    const char *note_id = args[0];
    const char *field = args[1];
    const char *value = args[2];
    if (!valid_id(note_id)) {
        fail("ID");
        return;
    }
    Note *note = note_by_id(state, note_id);
    if (note == NULL) {
        fail("NO_NOTE");
        return;
    }
    const char *error = NULL;
    int parsed = 0;
    if (!validate_field(field, value, &parsed, &error)) {
        fail(error);
        return;
    }
    HistEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.act = ACT_EDIT;
    snprintf(entry.id, sizeof(entry.id), "%s", note_id);
    entry.note = *note;
    history_record(state, &entry);
    if (strcmp(field, "title") == 0) {
        snprintf(note->title, sizeof(note->title), "%s", value);
    } else if (strcmp(field, "template") == 0) {
        note->tmpl = parsed;
    } else if (strcmp(field, "color") == 0) {
        note->color = parsed;
    } else if (strcmp(field, "font") == 0) {
        note->font = parsed;
    } else {
        note->priority = parsed;
    }
    printf("OK EDIT %s %s\n", note_id, field);
}

void cmd_remove(State *state, char **args, int argc) {
    if (argc != 1) {
        fail("SYNTAX");
        return;
    }
    const char *note_id = args[0];
    if (!valid_id(note_id)) {
        fail("ID");
        return;
    }
    Note *note = note_by_id(state, note_id);
    if (note == NULL) {
        fail("NO_NOTE");
        return;
    }
    HistEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.act = ACT_REMOVE;
    snprintf(entry.id, sizeof(entry.id), "%s", note_id);
    entry.note = *note;
    int count = 0;
    Store *store = &state->store;
    int slot = slot_of(state, note_id);
    for (int other = 0; other < store->len; other++) {
        if (store->adj[(size_t)slot * (size_t)store->cap + (size_t)other]) {
            count += 1;
        }
    }
    entry.nbr_count = count;
    if (count > 0) {
        entry.nbrs =
            (char(*)[MAX_ID + 1])calloc((size_t)count, sizeof(char[MAX_ID + 1]));
        if (entry.nbrs == NULL) {
            fprintf(stderr, "ERR MEMORY\n");
            exit(1);
        }
    }
    int cursor = 0;
    for (int other = 0; other < store->len; other++) {
        if (store->adj[(size_t)slot * (size_t)store->cap + (size_t)other]) {
            snprintf(entry.nbrs[cursor], MAX_ID + 1, "%s",
                     store->slots[other].id);
            cursor += 1;
        }
    }
    history_record(state, &entry);
    remove_note_raw(state, note_id);
    printf("OK REMOVE %s\n", note_id);
}

void cmd_link(State *state, char **args, int argc) {
    if (argc != 3) {
        fail("SYNTAX");
        return;
    }
    const char *first = args[0];
    const char *second = args[1];
    if (!valid_id(first)) {
        fail("ID");
        return;
    }
    if (!valid_id(second)) {
        fail("ID");
        return;
    }
    int mode = 0;
    if (!parse_mode(args[2], &mode)) {
        fail("MODE");
        return;
    }
    if (strcmp(first, second) == 0) {
        fail("SELF_LINK");
        return;
    }
    if (!has_note(state, first) || !has_note(state, second)) {
        fail("NO_NOTE");
        return;
    }
    int linked = are_linked(state, first, second);
    if (mode == 1 && linked) {
        fail("ALREADY_LINKED");
        return;
    }
    if (mode == 0 && !linked) {
        fail("NOT_LINKED");
        return;
    }
    HistEntry entry;
    memset(&entry, 0, sizeof(entry));
    entry.act = ACT_LINK;
    snprintf(entry.id, sizeof(entry.id), "%s", first);
    snprintf(entry.other, sizeof(entry.other), "%s", second);
    entry.prev = linked ? 1 : 0;
    history_record(state, &entry);
    set_link_raw(state, first, second, mode);
    printf("OK LINK %s %s %d\n", first, second, mode);
}
