"""Stateful dungeon operations: registration, entering, hints and solving."""

from domain import (
    HINT_COST,
    HINT_MAX,
    STATE_LOCKED,
    STATE_OPEN,
    STATE_SOLVED,
    clamp,
    make_room,
    payout_for,
)
from lexer import arg_int

NOT_INIT = "ERR STATE not_init"


def register_room(repo, journal, args):
    """Validate and append a locked room, recording a pre-mutation snapshot."""
    if not repo.initialized:
        return NOT_INIT
    if repo.is_full():
        return "ERR ROOM_LIMIT"
    rid = args["id"]
    if rid in repo.rooms:
        return "ERR DUP id={0}".format(rid)
    tier = arg_int(args, "tier", 1)
    reward = arg_int(args, "reward", 10)
    cost = arg_int(args, "cost", 1)
    room = make_room(rid, tier, reward, cost)
    if room is None:
        return "ERR ARG room"
    journal.record(repo.snapshot())
    repo.add(room)
    return "OK ROOM id={0} tier={1} reward={2} cost={3}".format(rid, tier, reward, cost)


def enter_room(repo, journal, args):
    """Pay the room cost and flip a locked room to OPEN."""
    if not repo.initialized:
        return NOT_INIT
    rid = args["room"]
    room = repo.get(rid)
    if room is None:
        return "ERR NO_ROOM id={0}".format(rid)
    if room.state != STATE_LOCKED:
        return "ERR ROOM_STATE id={0} state={1}".format(rid, room.state)
    if repo.focus < room.cost:
        return "ERR FOCUS need={0} have={1}".format(room.cost, repo.focus)
    journal.record(repo.snapshot())
    repo.focus -= room.cost
    room.state = STATE_OPEN
    repo.turns += 1
    return "OK ENTER id={0} focus={1}".format(rid, repo.focus)


def use_hint(repo, journal, args):
    """Spend focus on one hint for an open room."""
    if not repo.initialized:
        return NOT_INIT
    rid = args["room"]
    room = repo.get(rid)
    if room is None:
        return "ERR NO_ROOM id={0}".format(rid)
    if room.state != STATE_OPEN:
        return "ERR ROOM_STATE id={0} state={1}".format(rid, room.state)
    if room.hints >= HINT_MAX:
        return "ERR HINT_LIMIT id={0}".format(rid)
    if repo.focus < HINT_COST:
        return "ERR FOCUS need={0} have={1}".format(HINT_COST, repo.focus)
    journal.record(repo.snapshot())
    room.hints += 1
    repo.focus -= HINT_COST
    repo.turns += 1
    return "OK HINT id={0} hints={1} focus={2}".format(rid, room.hints, repo.focus)


def solve_room(repo, journal, args):
    """Score an open puzzle with hint-scaled payout and small regains."""
    if not repo.initialized:
        return NOT_INIT
    rid = args["room"]
    room = repo.get(rid)
    if room is None:
        return "ERR NO_ROOM id={0}".format(rid)
    if room.state != STATE_OPEN:
        return "ERR ROOM_STATE id={0} state={1}".format(rid, room.state)
    payout = payout_for(room.reward, room.hints)
    journal.record(repo.snapshot())
    room.payout = payout
    room.state = STATE_SOLVED
    repo.score += payout
    repo.focus = clamp(repo.focus + 2, 0, repo.focus_cap)
    repo.hp = clamp(repo.hp + room.tier * 2, 0, repo.maxhp)
    repo.turns += 1
    solved = repo.counts()[0]
    return "OK SOLVE id={0} payout={1} score={2} solved={3}".format(
        rid, payout, repo.score, solved
    )
