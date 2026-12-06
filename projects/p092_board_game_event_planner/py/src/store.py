"""Fixed-capacity entity store plus snapshot/restore support."""
import copy

MAX_EVENTS = 64
MAX_PLAYERS = 128
MAX_GAMES = 128
MAX_SESSIONS = 64
MAX_ATTENDEES = 512
MAX_HISTORY = 64


class State:
    """Whole engine state held in plain dictionaries and one attendee list."""

    def __init__(self):
        self.events = {}
        self.players = {}
        self.games = {}
        self.sessions = {}
        self.attendees = []


def init_state():
    return State()


def snapshot(state):
    """Deep copy used by the undo stack."""
    return copy.deepcopy(state)


def find_event(state, eid):
    return state.events.get(eid)


def find_player(state, pid):
    return state.players.get(pid)


def find_game(state, gid):
    return state.games.get(gid)


def find_session(state, eid):
    return state.sessions.get(eid)


def find_attendee(state, eid, pid):
    for row in state.attendees:
        if row["eid"] == eid and row["pid"] == pid:
            return row
    return None


def add_attendee(state, eid, pid, pref):
    row = {"eid": eid, "pid": pid, "pref": pref}
    state.attendees.append(row)
    return row


def remove_attendee(state, eid, pid):
    kept = []
    found = False
    for row in state.attendees:
        if row["eid"] == eid and row["pid"] == pid:
            found = True
            continue
        kept.append(row)
    state.attendees = kept
    return found


def party_of(state, eid):
    """All attendee rows for an event, in insertion order."""
    return [row for row in state.attendees if row["eid"] == eid]
