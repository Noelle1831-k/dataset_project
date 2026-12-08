"""stdin/stdout command router for the deterministic battle simulator."""
import sys
from lexer import InputError, tokenize, decode_fields, decode_int, require_all, optional_fields
from domain import SIDES, ROLES, SKILLS, valid_identifier
from ops import BattleEngine
from metrics import render_report
from search import filter_units, SORT_FIELDS


def run_command(engine, command, fields):
    """Dispatch one decoded command and return protocol output lines."""
    if command in ("EXIT", "QUIT"):
        if fields:
            raise InputError("ARG")
        return ["OK BYE"], True
    if command == "INIT":
        optional_fields(fields, {"teama", "teamb"})
        team_a = fields.get("teama", "BLUE")
        team_b = fields.get("teamb", "RED")
        if not valid_identifier(team_a) or not valid_identifier(team_b):
            raise InputError("ARG")
        return [engine.init(team_a, team_b)], False
    if command == "REGISTER":
        values = require_all(fields, ("id", "side", "role", "hp", "atk", "def", "spd"))
        uid, side, role = values[0], values[1].upper(), values[2].lower()
        if not valid_identifier(uid):
            raise InputError("ARG")
        if side not in SIDES or role not in ROLES:
            raise InputError("ARG")
        hp = decode_int(values[3], 1, 9999)
        atk = decode_int(values[4], 1, 999)
        defense = decode_int(values[5], 0, 999)
        spd = decode_int(values[6], 1, 999)
        return [engine.register(uid, side, role, hp, atk, defense, spd)], False
    if command == "ACT":
        values = require_all(fields, ("actor", "target", "skill"))
        skill = values[2].lower()
        if not valid_identifier(values[0]) or not valid_identifier(values[1]) or skill not in SKILLS:
            raise InputError("ARG")
        return [engine.act(values[0], values[1], skill)], False
    if command == "UNDO":
        if fields:
            raise InputError("ARG")
        return [engine.undo()], False
    if command == "STATE":
        if fields:
            raise InputError("ARG")
        return [engine.status_line()] + engine.unit_lines(), False
    if command == "REPORT":
        optional_fields(fields, {"side", "role", "sort", "top"})
        side = fields.get("side", "").upper() or None
        role = fields.get("role", "").lower() or None
        field = fields.get("sort", "hp").lower()
        top = decode_int(fields.get("top", "20"), 1, 20)
        if side is not None and side not in SIDES:
            raise InputError("ARG")
        if role is not None and role not in ROLES:
            raise InputError("ARG")
        if field not in SORT_FIELDS:
            raise InputError("ARG")
        selected = filter_units(engine.registry.units(), side, role)
        return render_report(selected, field, top), False
    raise InputError("UNKNOWN")


def main():
    """Consume lines until EOF, EXIT, or QUIT; errors never change exit status."""
    engine = BattleEngine()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        try:
            command, fields = decode_fields(tokens)
            lines, stop = run_command(engine, command, fields)
            for line in lines:
                print(line)
            if stop:
                break
        except InputError as error:
            print(f"ERR {error.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
