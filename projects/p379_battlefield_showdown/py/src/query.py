"""Filtering, listing and full-state scans."""


def alive_units(arena):
    return [u for u in arena.order if u.is_alive()]


def team_units(arena, team):
    return [u for u in arena.order if u.team == team]


def team_alive(arena, team):
    return [u for u in arena.order if u.team == team and u.is_alive()]


def cmd_list(arena, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    team = tokens[1].upper()
    if team != "A" and team != "B":
        return ["ERR ARG"]
    rows = sorted(team_alive(arena, team), key=lambda u: u.uid)
    lines = ["OK LIST " + team + " " + str(len(rows))]
    for unit in rows:
        lines.append(unit.uid + " " + str(unit.hp) + " " + str(unit.atk) + " "
                     + str(unit.kills))
    return lines


def cmd_state(arena, tokens):
    if not arena.initialized:
        return ["ERR NO_STATE"]
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    lines = ["OK STATE " + str(len(arena.order))]
    for unit in arena.order:
        status = "ALIVE"
        if not unit.is_alive():
            status = "DEAD"
        lines.append(unit.uid + " " + unit.team + " " + str(unit.hp) + " "
                     + str(unit.max_hp) + " " + str(unit.atk) + " "
                     + str(unit.kills) + " " + status)
    return lines
