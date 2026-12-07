"""Command table, argument validation and the stdin/stdout engine loop."""
import sys
from domain import TYPES, WEAPONS, normalize_sector
from lexer import check_keys, parse_int, require, tokenize
from metrics import render_report
from ops import OperationEngine
from search import top_threats

KEYS = {
    "INIT": {"base", "difficulty"},
    "DEPLOY": {"sector", "type", "power"},
    "STRIKE": {"id", "weapon"},
    "ROLLBACK": {"steps"},
    "FILTER": {"sector", "type", "status", "min_power", "max_power", "top"},
    "REPORT": set(),
    "EXIT": set(),
}
BASE_CHARS = set("abcdefghijklmnopqrstuvwxyz0123456789_")


def deploy_command(engine, args):
    """Validate and execute a contact deployment."""
    sector_raw, err = require(args, "sector")
    if err:
        return [err]
    kind, err = require(args, "type")
    if err:
        return [err]
    power_raw, err = require(args, "power")
    if err:
        return [err]
    sector = normalize_sector(sector_raw)
    if sector is None or kind not in TYPES:
        return ["ERR BAD_ARG key=" + ("sector" if sector is None else "type")]
    power, err = parse_int(power_raw, "power", 1, 999)
    if err:
        return [err]
    result = engine.deploy(sector, kind, power)
    alien = result["alien"]
    return ["OK DEPLOY id=" + str(alien.ident) + " sector=" + sector + " type="
            + kind + " power=" + str(power) + " hp=" + str(alien.max_hp)
            + " max_hp=" + str(alien.max_hp) + " revision="
            + str(result["revision"])]


def strike_command(engine, args):
    """Validate and execute one weapon strike."""
    ident_raw, err = require(args, "id")
    if err:
        return [err]
    weapon, err = require(args, "weapon")
    if err:
        return [err]
    ident, err = parse_int(ident_raw, "id", 1, 2147483647)
    if err:
        return [err]
    if weapon not in WEAPONS:
        return ["ERR BAD_ARG key=weapon"]
    result = engine.strike(ident, weapon)
    if not result["ok"]:
        return [result["error"]]
    alien = result["alien"]
    return ["OK STRIKE id=" + str(ident) + " weapon=" + weapon + " damage="
            + str(result["damage"]) + " hp=" + str(alien.hp) + " status="
            + alien.status + " score_gain=" + str(result["gain"])
            + " total_score=" + str(result["total"]) + " revision="
            + str(result["revision"])]


def filter_command(engine, args):
    """Validate optional filters and render a stable threat slice."""
    if "sector" in args:
        sector = normalize_sector(args["sector"])
        if sector is None:
            return ["ERR BAD_ARG key=sector"]
    else:
        sector = None
    kind = args.get("type")
    if kind is not None and kind not in TYPES:
        return ["ERR BAD_ARG key=type"]
    status = args.get("status")
    if status is not None and status not in ("active", "down"):
        return ["ERR BAD_ARG key=status"]
    low, err = parse_int(args.get("min_power", "0"), "min_power", 0, 999)
    if err:
        return [err]
    high, err = parse_int(args.get("max_power", "999"), "max_power", 0, 999)
    if err:
        return [err]
    top, err = parse_int(args.get("top", "10"), "top", 1, 100)
    if err:
        return [err]
    if low > high:
        return ["ERR BAD_ARG key=min_power"]
    matched, chosen = top_threats(engine.state.registry, sector, kind, status,
                                  low, high, top)
    lines = ["FILTER matched=" + str(matched) + " shown=" + str(len(chosen))]
    for alien in chosen:
        lines.append("CONTACT id=" + str(alien.ident) + " sector=" + alien.sector
                     + " type=" + alien.kind + " power=" + str(alien.power)
                     + " hp=" + str(alien.hp) + " status=" + alien.status)
    return lines


def dispatch(engine, command):
    """Route one parsed command; all recoverable errors are plain output."""
    name = command["cmd"]
    if name not in KEYS:
        return ["ERR UNKNOWN_CMD"], False
    bad = check_keys(command, KEYS[name])
    if bad:
        return [bad], False
    if name == "EXIT":
        return ["OK EXIT revision=" + str(engine.state.revision)], True
    if name == "INIT":
        base, err = require(command["args"], "base")
        if err:
            return [err], False
        difficulty, err = parse_int(command["args"].get("difficulty", ""),
                                    "difficulty", 1, 5)
        if err:
            return [err], False
        normalized = base.lower()
        if (len(normalized) < 1 or len(normalized) > 16
                or normalized[0] not in BASE_CHARS
                or any(ch not in BASE_CHARS for ch in normalized)):
            return ["ERR BAD_ARG key=base"], False
        engine.initialize(normalized, difficulty)
        return ["OK INIT base=" + normalized + " difficulty=" + str(difficulty)
                + " revision=0"], False
    if not engine.state.initialized:
        return ["ERR NO_INIT"], False
    if name == "DEPLOY":
        return deploy_command(engine, command["args"]), False
    if name == "STRIKE":
        return strike_command(engine, command["args"]), False
    if name == "ROLLBACK":
        steps, err = parse_int(command["args"].get("steps", ""), "steps", 1,
                               10000)
        if err:
            return [err], False
        result = engine.rollback(steps)
        if not result["ok"]:
            return [result["error"]], False
        return ["OK ROLLBACK steps=" + str(steps) + " revision="
                + str(result["revision"]) + " active=" + str(result["active"])
                + " total=" + str(result["total"]) + " score="
                + str(result["score"])], False
    if name == "FILTER":
        return filter_command(engine, command["args"]), False
    return render_report(engine.state), False


def main():
    """Consume commands until EOF or a successful EXIT."""
    engine = OperationEngine()
    for raw in sys.stdin:
        parsed = tokenize(raw)
        if parsed is None:
            continue
        if "error" in parsed:
            print(parsed["error"])
            continue
        lines, stop = dispatch(engine, parsed)
        for line in lines:
            print(line)
        if stop:
            break


if __name__ == "__main__":
    main()
