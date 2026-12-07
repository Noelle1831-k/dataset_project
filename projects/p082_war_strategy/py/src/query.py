from parser import error
from store import valid_tid


def state_text(game, tid):
    if not valid_tid(game, tid):
        return error("BAD_TERRITORY")
    territory = game["terr"][tid - 1]
    parts = ["STATE", str(tid), str(territory["owner"]), str(territory["garrison"]),
             str(territory["level"]), str(territory["value"])]
    return " ".join(parts)


def owner_lines(game, owner):
    if owner != 0 and owner != 1:
        return [error("BAD_OWNER")]
    lines = []
    for index in range(1, game["n"] + 1):
        territory = game["terr"][index - 1]
        if territory["owner"] != owner:
            continue
        parts = ["T", str(index), str(territory["owner"]), str(territory["garrison"]),
                 str(territory["level"]), str(territory["value"])]
        lines.append(" ".join(parts))
    lines.append("COUNT " + str(len(lines)))
    return lines
