"""NoteConnect stdin/stdout command dispatcher."""

import sys

import history
import mutations
import parser
import query
import store as storage


def run_query(store, tokens):
    if len(tokens) < 2:
        return ["ERR SYNTAX"]
    action = tokens[1]
    if action == "NOTE":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        note_id = parser.parse_id(tokens[2])
        return ["ERR ID"] if note_id is None else query.note_lines(store, note_id)
    if action == "LIST":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        tag = tokens[2]
        if tag != "*" and not parser.valid_text(tag):
            return ["ERR TAG"]
        return query.list_tag(store, tag)
    if action == "RANK":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        limit = parser.parse_positive(tokens[2])
        return ["ERR RANGE"] if limit is None else query.top_notes(store, limit)
    if action == "PATH":
        if len(tokens) != 4:
            return ["ERR SYNTAX"]
        first = parser.parse_id(tokens[2])
        second = parser.parse_id(tokens[3])
        if first is None or second is None:
            return ["ERR ID"]
        return query.path_lines(store, first, second)
    if action == "SUGGEST":
        if len(tokens) != 4:
            return ["ERR SYNTAX"]
        note_id = parser.parse_id(tokens[2])
        if note_id is None:
            return ["ERR ID"]
        limit = parser.parse_positive(tokens[3])
        if limit is None:
            return ["ERR RANGE"]
        return query.suggest_lines(store, note_id, limit)
    if action == "STATS":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        return query.stats_lines(store)
    return ["ERR UNKNOWN"]


def dispatch(store, history, tokens):
    command = tokens[0]
    if command == "ADD":
        if len(tokens) != 5:
            return ["ERR SYNTAX"]
        fields, error = parser.parse_note_fields(tokens[1:])
        if error is not None:
            return [error]
        ok, message = mutations.add_note(store, history, *fields)
        return [message]
    if command == "UPDATE":
        if len(tokens) != 5:
            return ["ERR SYNTAX"]
        fields, error = parser.parse_note_fields(tokens[1:])
        if error is not None:
            return [error]
        ok, message = mutations.update_note(store, history, *fields)
        return [message]
    if command == "DELETE":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        note_id = parser.parse_id(tokens[1])
        if note_id is None:
            return ["ERR ID"]
        ok, message = mutations.delete_note(store, history, note_id)
        return [message]
    if command in ("LINK", "UNLINK"):
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        first = parser.parse_id(tokens[1])
        second = parser.parse_id(tokens[2])
        if first is None or second is None:
            return ["ERR ID"]
        if command == "LINK":
            ok, message = mutations.link_notes(store, history, first, second)
        else:
            ok, message = mutations.unlink_notes(store, history, first, second)
        return [message]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        ok, message = mutations.undo(store, history)
        return [message]
    if command == "QUERY":
        return run_query(store, tokens)
    return ["ERR UNKNOWN"]


def main():
    store = storage.Store()
    actions = history.History()
    for raw_line in sys.stdin:
        tokens = parser.split_tokens(raw_line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        lines = dispatch(store, actions, tokens)
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
