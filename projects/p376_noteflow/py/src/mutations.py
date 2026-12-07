import history
import parser
import store


def fail(code):
    print(f"ERR {code}")


def cmd_add(state, args):
    if len(args) != 6:
        return fail("SYNTAX")
    note_id, title, template, color, font, priority_text = args
    if not parser.valid_id(note_id):
        return fail("ID")
    if not parser.valid_title(title):
        return fail("TITLE")
    template_id = parser.enum_index(template, parser.TEMPLATES)
    if template_id < 0:
        return fail("TEMPLATE")
    color_id = parser.enum_index(color, parser.COLORS)
    if color_id < 0:
        return fail("COLOR")
    font_id = parser.enum_index(font, parser.FONTS)
    if font_id < 0:
        return fail("FONT")
    priority = parser.parse_int(priority_text, 1, 100)
    if priority is None:
        return fail("PRIORITY")
    if store.has_note(state, note_id):
        return fail("DUP")
    note = {"id": note_id, "title": title, "template": template_id,
            "color": color_id, "font": font_id, "priority": priority}
    history.record(state, {"act": "ADD", "id": note_id})
    store.add_note_raw(state, note)
    print(f"OK ADD {note_id}")


def cmd_edit(state, args):
    if len(args) != 3:
        return fail("SYNTAX")
    note_id, field, value = args
    if not parser.valid_id(note_id):
        return fail("ID")
    if not store.has_note(state, note_id):
        return fail("NO_NOTE")
    if field not in parser.FIELDS:
        return fail("FIELD")
    parsed, error = parser.validate_field(field, value)
    if error is not None:
        return fail(error)
    previous = store.clone_note(store.get_note(state, note_id))
    history.record(state, {"act": "EDIT", "id": note_id, "note": previous})
    state["notes"][note_id][field] = parsed
    print(f"OK EDIT {note_id} {field}")


def cmd_remove(state, args):
    if len(args) != 1:
        return fail("SYNTAX")
    note_id = args[0]
    if not parser.valid_id(note_id):
        return fail("ID")
    note = store.get_note(state, note_id)
    if note is None:
        return fail("NO_NOTE")
    entry = {"act": "REMOVE", "id": note_id, "note": store.clone_note(note),
             "neighbors": store.neighbors(state, note_id)}
    history.record(state, entry)
    store.remove_note_raw(state, note_id)
    print(f"OK REMOVE {note_id}")


def cmd_link(state, args):
    if len(args) != 3:
        return fail("SYNTAX")
    first, second, mode_text = args
    if not parser.valid_id(first):
        return fail("ID")
    if not parser.valid_id(second):
        return fail("ID")
    mode = parser.parse_mode(mode_text)
    if mode is None:
        return fail("MODE")
    if first == second:
        return fail("SELF_LINK")
    if not store.has_note(state, first) or not store.has_note(state, second):
        return fail("NO_NOTE")
    linked = store.are_linked(state, first, second)
    if mode == 1 and linked:
        return fail("ALREADY_LINKED")
    if mode == 0 and not linked:
        return fail("NOT_LINKED")
    previous = 1 if linked else 0
    history.record(state, {"act": "LINK", "a": first, "b": second,
                           "prev": previous})
    store.set_link_raw(state, first, second, mode)
    print(f"OK LINK {first} {second} {mode}")
