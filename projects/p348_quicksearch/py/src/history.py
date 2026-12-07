"""Undo stack and inverse state transitions."""

from store import add_book, add_reading, find_index, remove_index, remove_reading


def record(state, kind, book=None, book_id=None, was_read=False):
    """Push one successful mutation onto the state's undo stack."""
    if "history" not in state:
        state["history"] = []
    action = {"kind": kind, "book": book, "book_id": book_id, "was_read": was_read}
    state["history"].append(action)


def depth(state):
    """Return the number of undoable actions."""
    return len(state.get("history", []))


def undo(state, count):
    """Undo up to count actions and return the number actually reversed."""
    done = 0
    stack = state.get("history", [])
    while done < count and stack:
        action = stack.pop()
        kind = action["kind"]
        if kind == "ADD":
            idx = find_index(state, action["book_id"])
            if idx >= 0:
                remove_index(state, idx)
        elif kind == "UPDATE":
            idx = find_index(state, action["book"]["id"])
            if idx >= 0:
                state["books"][idx] = dict(action["book"])
        elif kind == "DEL":
            add_book(state, dict(action["book"]))
            if action["was_read"]:
                add_reading(state, action["book"]["id"])
        elif kind == "READ":
            remove_reading(state, action["book_id"])
        elif kind == "DROP":
            add_reading(state, action["book_id"])
        done += 1
    return done


def undo_command(state, tokens, out):
    """Validate and execute the UNDO command."""
    from parser import parse_int

    if len(tokens) != 1 and len(tokens) != 2:
        out.append("ERR ARGS")
        return
    count = 1
    if len(tokens) == 2:
        count = parse_int(tokens[1])
        if count is None:
            out.append("ERR INT")
            return
        if count < 1 or count > 100:
            out.append("ERR RANGE")
            return
    if depth(state) == 0:
        out.append("ERR NO_UNDO")
        return
    done = undo(state, count)
    out.append("OK UNDO %d" % done)
