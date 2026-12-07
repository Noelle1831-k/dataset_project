#include "app.hpp"

void cmd_add(App &app, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        emit_error("SYNTAX");
        return;
    }
    const std::string &note_id = args[0];
    const std::string &title = args[1];
    if (!valid_id(note_id)) {
        emit_error("ID");
        return;
    }
    if (!valid_title(title)) {
        emit_error("TITLE");
        return;
    }
    int template_id = enum_index(args[2], TEMPLATES);
    if (template_id < 0) {
        emit_error("TEMPLATE");
        return;
    }
    int color_id = enum_index(args[3], COLORS);
    if (color_id < 0) {
        emit_error("COLOR");
        return;
    }
    int font_id = enum_index(args[4], FONTS);
    if (font_id < 0) {
        emit_error("FONT");
        return;
    }
    int priority = 0;
    if (!parse_int(args[5], 1, 100, priority)) {
        emit_error("PRIORITY");
        return;
    }
    if (has_note(app, note_id)) {
        emit_error("DUP");
        return;
    }
    Note note{note_id, title, template_id, color_id, font_id, priority};
    HistoryEntry entry{};
    entry.act = "ADD";
    entry.id = note_id;
    history_record(app, entry);
    add_note_raw(app, note);
    std::cout << "OK ADD " << note_id << "\n";
}

void cmd_edit(App &app, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        emit_error("SYNTAX");
        return;
    }
    const std::string &note_id = args[0];
    const std::string &field = args[1];
    const std::string &value = args[2];
    if (!valid_id(note_id)) {
        emit_error("ID");
        return;
    }
    const Note *existing = get_note(app, note_id);
    if (existing == nullptr) {
        emit_error("NO_NOTE");
        return;
    }
    if (std::find(FIELDS.begin(), FIELDS.end(), field) == FIELDS.end()) {
        emit_error("FIELD");
        return;
    }
    int numeric = 0;
    std::string error;
    if (!validate_field(field, value, numeric, error)) {
        emit_error(error);
        return;
    }
    Note previous = *existing;
    HistoryEntry entry{};
    entry.act = "EDIT";
    entry.id = note_id;
    entry.note = previous;
    history_record(app, entry);
    Note &note = app.notes[note_id];
    if (field == "title") {
        note.title = value;
    } else if (field == "template") {
        note.template_id = numeric;
    } else if (field == "color") {
        note.color_id = numeric;
    } else if (field == "font") {
        note.font_id = numeric;
    } else {
        note.priority = numeric;
    }
    std::cout << "OK EDIT " << note_id << " " << field << "\n";
}

void cmd_remove(App &app, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        emit_error("SYNTAX");
        return;
    }
    const std::string &note_id = args[0];
    if (!valid_id(note_id)) {
        emit_error("ID");
        return;
    }
    const Note *note = get_note(app, note_id);
    if (note == nullptr) {
        emit_error("NO_NOTE");
        return;
    }
    HistoryEntry entry{};
    entry.act = "REMOVE";
    entry.id = note_id;
    entry.note = *note;
    entry.neighbors = neighbors(app, note_id);
    history_record(app, entry);
    remove_note_raw(app, note_id);
    std::cout << "OK REMOVE " << note_id << "\n";
}

void cmd_link(App &app, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        emit_error("SYNTAX");
        return;
    }
    const std::string &first = args[0];
    const std::string &second = args[1];
    if (!valid_id(first) || !valid_id(second)) {
        emit_error("ID");
        return;
    }
    int mode = parse_mode(args[2]);
    if (mode < 0) {
        emit_error("MODE");
        return;
    }
    if (first == second) {
        emit_error("SELF_LINK");
        return;
    }
    if (!has_note(app, first) || !has_note(app, second)) {
        emit_error("NO_NOTE");
        return;
    }
    bool linked = are_linked(app, first, second);
    if (mode == 1 && linked) {
        emit_error("ALREADY_LINKED");
        return;
    }
    if (mode == 0 && !linked) {
        emit_error("NOT_LINKED");
        return;
    }
    HistoryEntry entry{};
    entry.act = "LINK";
    entry.a = first;
    entry.b = second;
    entry.prev = linked ? 1 : 0;
    history_record(app, entry);
    set_link_raw(app, first, second, mode);
    std::cout << "OK LINK " << first << " " << second << " " << mode << "\n";
}
