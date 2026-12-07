MAX_NOTES = 128
HISTORY_LIMIT = 32


def make_state():
    return {"notes": {}, "links": {}, "history": []}


def clone_note(note):
    return dict(note)


def has_note(state, note_id):
    return note_id in state["notes"]


def get_note(state, note_id):
    return state["notes"].get(note_id)


def add_note_raw(state, note):
    state["notes"][note["id"]] = dict(note)
    if note["id"] not in state["links"]:
        state["links"][note["id"]] = set()
    return True


def remove_note_raw(state, note_id):
    links = state["links"].get(note_id, set())
    for other in list(links):
        state["links"].get(other, set()).discard(note_id)
    state["links"].pop(note_id, None)
    state["notes"].pop(note_id, None)


def set_link_raw(state, first, second, mode):
    if first not in state["links"]:
        state["links"][first] = set()
    if second not in state["links"]:
        state["links"][second] = set()
    if mode == 1:
        state["links"][first].add(second)
        state["links"][second].add(first)
    else:
        state["links"][first].discard(second)
        state["links"][second].discard(first)


def are_linked(state, first, second):
    return second in state["links"].get(first, set())


def neighbors(state, note_id):
    return sorted(state["links"].get(note_id, set()))


def degree(state, note_id):
    return len(state["links"].get(note_id, set()))


def note_count(state):
    return len(state["notes"])


def edge_count(state):
    total = 0
    for note_id in state["notes"]:
        total += len(state["links"].get(note_id, set()))
    return total // 2


def sorted_ids(state):
    return sorted(state["notes"].keys())


def all_notes(state):
    return [state["notes"][note_id] for note_id in sorted_ids(state)]
