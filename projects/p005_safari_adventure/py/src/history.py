from store import MAX_HISTORY, animal_count, clone_snapshot, restore_snapshot


def push_snapshot(engine):
    snapshot = clone_snapshot(engine)
    engine["history"].append(snapshot)
    if len(engine["history"]) > MAX_HISTORY:
        del engine["history"][0]


def history_depth(engine):
    return len(engine["history"])


def cmd_undo(engine, tokens):
    if len(tokens) != 1:
        return "ERR SYNTAX"
    if not engine["initialized"] or not engine["history"]:
        return "ERR NO_UNDO"
    snapshot = engine["history"].pop()
    restore_snapshot(engine, snapshot)
    return f"OK UNDO day={engine['day']} animals={animal_count(engine)}"


def peek_day(engine):
    if not engine["history"]:
        return None
    return engine["history"][-1]["day"]
