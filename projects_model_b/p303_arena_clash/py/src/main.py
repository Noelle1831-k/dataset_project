"""Arena Clash stdin/stdout command router."""
import sys

from lexer import check_keys, parse_choice, parse_int, tokenize, valid_slug
from metrics import render_rank, render_stats
from ops import OperationEngine
from search import SORTS, rank_players


def bad(err):
    return False, "ERR " + err


def handle(engine, cmd, args):
    if cmd in ("EXIT", "QUIT"):
        if args:
            return False, "ERR ARGS"
        return True, None
    if cmd == "INIT":
        err = check_keys(args, (), ("mode", "limit"))
        if err:
            return bad(err)
        mode, err = parse_choice(args.get("mode", "team"), ("duel", "team"))
        if err:
            return bad(err)
        raw_limit = args.get("limit", "2" if mode == "duel" else "8")
        limit, err = parse_int(raw_limit, 1, 64)
        if err:
            return bad(err)
        if mode == "duel" and limit != 2:
            return bad("RANGE")
        return False, engine.init(mode, limit)[1]
    if cmd == "REGISTER":
        err = check_keys(args, ("id", "hero", "team", "atk", "def"))
        if err:
            return bad(err)
        pid = args["id"]
        if not valid_slug(pid):
            return bad("BAD_ID")
        hero, err = parse_choice(args["hero"], ("blade", "guard", "scout"))
        if err:
            return bad(err)
        team, err = parse_choice(args["team"], ("red", "blue"))
        if err:
            return bad(err)
        attack, err = parse_int(args["atk"], 1, 20)
        if err:
            return bad(err)
        defense, err = parse_int(args["def"], 0, 20)
        if err:
            return bad(err)
        _, message = engine.register(pid, hero, team, attack, defense)
        return False, message
    if cmd == "STRIKE":
        err = check_keys(args, ("attacker", "target", "power"))
        if err:
            return bad(err)
        power, err = parse_int(args["power"], 0, 20)
        if err:
            return bad(err)
        _, message = engine.strike(args["attacker"], args["target"], power)
        return False, message
    if cmd == "REMOVE":
        err = check_keys(args, ("id",))
        if err:
            return bad(err)
        if not valid_slug(args["id"]):
            return bad("BAD_ID")
        _, message = engine.remove(args["id"])
        return False, message
    if cmd == "ROLLBACK":
        err = check_keys(args, ("steps",))
        if err:
            return bad(err)
        steps, err = parse_int(args["steps"], 1, 20)
        if err:
            return bad(err)
        _, message = engine.rollback(steps)
        return False, message
    if cmd == "LEADERBOARD":
        err = check_keys(args, (), ("team", "status", "sort", "limit"))
        if err:
            return bad(err)
        team, err = parse_choice(args.get("team", "all"), ("all", "red", "blue"))
        if err:
            return bad(err)
        status, err = parse_choice(args.get("status", "all"), ("all", "active", "down"))
        if err:
            return bad(err)
        mode, err = parse_choice(args.get("sort", "score"), SORTS)
        if err:
            return bad(err)
        limit, err = parse_int(args.get("limit", "5"), 1, 20)
        if err:
            return bad(err)
        rows = rank_players(engine.registry.players, team, status, mode, limit)
        return False, "\n".join(render_rank(rows, mode))
    if cmd == "STATS":
        if args:
            return bad("ARGS")
        return False, render_stats(engine)
    return bad("UNKNOWN_CMD")


def main():
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        cmd, args, err = tokenize(line)
        if err:
            print("ERR " + err)
            continue
        try:
            stop, output = handle(engine, cmd, args)
        except Exception:
            stop, output = False, "ERR INTERNAL"
        if output:
            print(output)
        if stop:
            break


if __name__ == "__main__":
    main()
