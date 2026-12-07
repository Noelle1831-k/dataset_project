import copy
from parser import parse_int

MAX_HISTORY = 50
STACK = []


def reset_history():
    STACK.clear()


def depth():
    return len(STACK)


def push(state):
    snap = copy.deepcopy(state)
    if len(STACK) >= MAX_HISTORY:
        del STACK[0]
    STACK.append(snap)


def undo(state, count):
    if count < 1 or count > len(STACK):
        return False
    snap = None
    for _ in range(count):
        snap = STACK.pop()
    state.initialized = snap.initialized
    state.capital = snap.capital
    state.day = snap.day
    state.facilities = copy.deepcopy(snap.facilities)
    state.guests = copy.deepcopy(snap.guests)
    state.revenue_total = snap.revenue_total
    state.upkeep_total = snap.upkeep_total
    state.happy_total = snap.happy_total
    state.stayed_total = snap.stayed_total
    return True


def cmd_undo(state, tokens):
    if len(tokens) < 1 or len(tokens) > 2:
        print("ERR SYNTAX")
        return
    count = 1 if len(tokens) == 1 else parse_int(tokens[1], 1, 50)
    if count is None:
        print("ERR ARG")
        return
    if not undo(state, count):
        print("ERR VOID")
        return
    print(f"OK UNDO {count} {state.capital} {state.day}")
