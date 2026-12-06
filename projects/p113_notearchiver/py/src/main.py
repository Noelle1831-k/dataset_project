"""NoteArchiver stdin-to-stdout command dispatcher."""

import sys

from analytics import compute_stats, format_stats
from history import undo_last
from mutations import add_note, add_tag, archive_note, restore_note
from parser import parse_id, parse_uint, score_in_range, tokenize, valid_name
from query import search_archived
from ranking import rank_matches
from store import new_state


def reject(code):
    """Emit a protocol error while keeping the process alive."""
    print(f"ERR {code}")


def handle_add(tokens, state, history):
    if len(tokens) != 5:
        reject("ARGS")
        return
    note_id = parse_id(tokens[1])
    score = parse_uint(tokens[3])
    if note_id is None or score is None:
        reject("INT")
        return
    if not valid_name(tokens[2]) or not valid_name(tokens[4]):
        reject("NAME")
        return
    if not score_in_range(score):
        reject("RANGE")
        return
    error = add_note(state, history, note_id, tokens[2], score, tokens[4])
    if error is not None:
        reject(error)
    else:
        print(f"OK ADD {note_id}")


def handle_state_change(tokens, state, history, archived):
    command = "ARCH" if archived else "REST"
    if len(tokens) != 2:
        reject("ARGS")
        return
    note_id = parse_id(tokens[1])
    if note_id is None:
        reject("INT")
        return
    if archived:
        error = archive_note(state, history, note_id)
    else:
        error = restore_note(state, history, note_id)
    if error is not None:
        reject(error)
    else:
        print(f"OK {command} {note_id}")


def handle_tag(tokens, state, history):
    if len(tokens) != 3:
        reject("ARGS")
        return
    note_id = parse_id(tokens[1])
    if note_id is None:
        reject("INT")
        return
    if not valid_name(tokens[2]):
        reject("NAME")
        return
    error = add_tag(state, history, note_id, tokens[2])
    if error is not None:
        reject(error)
    else:
        print(f"OK TAG {note_id} {tokens[2]}")


def handle_search(tokens, state):
    if len(tokens) != 3:
        reject("ARGS")
        return
    if not valid_name(tokens[1]):
        reject("NAME")
        return
    minimum = parse_uint(tokens[2])
    if minimum is None:
        reject("INT")
        return
    if not score_in_range(minimum):
        reject("RANGE")
        return
    matches = rank_matches(search_archived(state, tokens[1], minimum))
    print(f"OK {len(matches)}")
    for note in matches:
        print(f"N {note['id']} {note['score']} {note['notebook']}")


def handle_stats(tokens, state):
    if len(tokens) != 2:
        reject("ARGS")
        return
    if not valid_name(tokens[1]):
        reject("NAME")
        return
    print(format_stats(compute_stats(state, tokens[1])))


def handle_undo(state, history):
    error = undo_last(history, state)
    if error is not None:
        reject(error)
    else:
        print("OK UNDO")


def dispatch(tokens, state, history):
    """Route one tokenized command to its handler."""
    command = tokens[0]
    if command == "ADD":
        handle_add(tokens, state, history)
    elif command == "ARCH" or command == "REST":
        handle_state_change(tokens, state, history, command == "ARCH")
    elif command == "TAG":
        handle_tag(tokens, state, history)
    elif command == "SEARCH":
        handle_search(tokens, state)
    elif command == "STATS":
        handle_stats(tokens, state)
    elif command == "UNDO":
        if len(tokens) != 1:
            reject("ARGS")
        else:
            handle_undo(state, history)
    else:
        reject("CMD")


def main():
    """Read protocol lines until EOF or QUIT."""
    state = new_state()
    history = []
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        tokens = tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            if len(tokens) == 1:
                break
            reject("ARGS")
            continue
        dispatch(tokens, state, history)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
