"""Snapshot stack: one snapshot per applied mutation, LIFO rollback."""

DEPTH_LIMIT = 2000


def clone_players(players):
    out = {}
    for pid in players:
        p = players[pid]
        out[pid] = {"id": p["id"], "x": p["x"], "y": p["y"], "hp": p["hp"],
                    "kills": p["kills"], "weapon": p["weapon"],
                    "vest": p["vest"], "squad": p["squad"]}
    return out


def snapshot(a):
    return {"players": clone_players(a["players"]), "zw": a["zw"],
            "zh": a["zh"], "kills": a["kills"], "turns": a["turns"]}


def record(a):
    a["hist"].append(snapshot(a))
    a["turns"] += 1
    while len(a["hist"]) > DEPTH_LIMIT:
        a["hist"].pop(0)
    return len(a["hist"])


def depth(a):
    return len(a["hist"])


def undo(a, args):
    if len(args) > 1:
        return "ERR BAD_ARGS"
    if a is None:
        return "ERR NO_INIT"
    k = 1
    if len(args) == 1:
        k = None
        tok = args[0]
        if not tok:
            return "ERR BAD_ARGS"
        body = tok
        if body[0] == "-" or body[0] == "+":
            body = body[1:]
        if not body:
            return "ERR BAD_ARGS"
        for ch in body:
            if ch < "0" or ch > "9":
                return "ERR BAD_ARGS"
        k = int(tok)
    if k < 0:
        return "ERR BAD_ARGS"
    actual = k
    if actual > len(a["hist"]):
        actual = len(a["hist"])
    if actual > 0:
        target = a["hist"][len(a["hist"]) - actual]
        a["players"] = clone_players(target["players"])
        a["zw"] = target["zw"]
        a["zh"] = target["zh"]
        a["kills"] = target["kills"]
        a["turns"] = target["turns"]
        del a["hist"][len(a["hist"]) - actual:]
    return "OK UNDO " + str(actual)
