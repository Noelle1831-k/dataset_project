"""Command router and deterministic stdin-to-stdout session loop."""
import sys

from domain import ROLES, STATUSES
from lexer import (decode_int, decode_role, decode_token, exact_keys,
                   optional_keys, split_command)
from metrics import (history_lines, member_lines, quest_detail_lines,
                     quest_lines, summary_lines)
from ops import OperationEngine
from search import (bounded, filter_members, filter_quests, sort_members,
                    sort_quests)


def emit_error(code):
    """Write one canonical error line without terminating the session."""
    print("ERR %s" % code)


def decode_enum(raw, allowed):
    """Normalize a lowercase enum token and return (value, error)."""
    if not isinstance(raw, str):
        return "", "BAD_ARG"
    value = raw.lower()
    if value not in allowed:
        return "", "BAD_ARG"
    return value, None


def handle_report(engine, args):
    """Validate report filters, query the indexes, and format lines."""
    view, err = decode_enum(args.get("view", ""), ("summary", "quests", "members", "quest", "history"))
    if err is not None:
        return None, err
    optional = ("status", "role", "min_difficulty", "sort", "limit", "id", "min_points")
    err = optional_keys(args, ("view",), optional)
    if err is not None:
        return None, err
    if view == "summary":
        err = exact_keys(args, ("view",))
        return (summary_lines(engine), None) if err is None else (None, err)
    role_map = {mid: member.role for mid, member in engine.state.members.items()}
    if view == "history":
        err = optional_keys(args, ("view",), ("limit",))
        if err is not None:
            return None, err
        limit = None
        if "limit" in args:
            limit, err = decode_int(args["limit"], 1, 80)
            if err is not None:
                return None, err
        return history_lines(engine.journal.history_rows(limit)), None
    if view == "quest":
        err = optional_keys(args, ("view",), ("id",))
        if err is not None or "id" not in args:
            return None, "SYNTAX"
        quest_id, err = decode_token(args["id"], 16)
        if err is not None:
            return None, err
        quest = engine.repo.quest(quest_id)
        if quest is None:
            return None, "NOT_FOUND"
        row = [item for item in engine.repo.quest_rows() if item["id"] == quest_id][0]
        return quest_detail_lines(row), None
    limit = None
    if "limit" in args:
        limit, err = decode_int(args["limit"], 1, 20)
        if err is not None:
            return None, err
    role = None
    if "role" in args:
        role, err = decode_role(args["role"])
        if err is not None:
            return None, err
    if view == "quests":
        status = None
        if "status" in args:
            status, err = decode_enum(args["status"], STATUSES)
            if err is not None:
                return None, err
        floor = None
        if "min_difficulty" in args:
            floor, err = decode_int(args["min_difficulty"], 1, 5)
            if err is not None:
                return None, err
        mode = "id"
        if "sort" in args:
            mode, err = decode_enum(args["sort"], ("id", "status", "reward", "progress", "difficulty"))
            if err is not None:
                return None, err
        rows = filter_quests(engine.repo.quest_rows(), role_map, status, role, floor)
        rows = bounded(sort_quests(rows, mode), limit)
        return quest_lines(rows), None
    points = None
    if "min_points" in args:
        points, err = decode_int(args["min_points"], 0, 100000)
        if err is not None:
            return None, err
    mode = "id"
    if "sort" in args:
        mode, err = decode_enum(args["sort"], ("id", "points", "completed", "active"))
        if err is not None:
            return None, err
    rows = filter_members(engine.repo.member_rows(), role, points)
    rows = bounded(sort_members(rows, mode), limit)
    return member_lines(rows), None


def dispatch(engine, command, args):
    """Route one parsed command and return (lines, error, stop)."""
    if command == "INIT":
        err = exact_keys(args, ("party", "capacity"))
        if err is not None:
            return None, err, False
        party, err = decode_token(args["party"], 24)
        capacity, err2 = decode_int(args["capacity"], 1, 12)
        if err is not None:
            return None, err, False
        if err2 is not None:
            return None, err2, False
        data = engine.init_party(party, capacity)
        return data["lines"], data["code"], False
    if command == "REGISTER":
        err = exact_keys(args, ("member", "name", "role"))
        if err is not None:
            return None, err, False
        member_id, err = decode_token(args["member"], 16)
        name, err2 = decode_token(args["name"], 24)
        role, err3 = decode_role(args["role"])
        if err or err2 or err3:
            return None, err or err2 or err3, False
        data = engine.register_member(member_id, name, role)
        return data["lines"], data["code"], False
    if command == "QUEST":
        err = exact_keys(args, ("quest", "title", "difficulty", "reward"))
        if err is not None:
            return None, err, False
        quest_id, err = decode_token(args["quest"], 16)
        title, err2 = decode_token(args["title"], 24)
        difficulty, err3 = decode_int(args["difficulty"], 1, 5)
        reward, err4 = decode_int(args["reward"], 10, 500)
        if err or err2 or err3 or err4:
            return None, err or err2 or err3 or err4, False
        data = engine.create_quest(quest_id, title, difficulty, reward)
        return data["lines"], data["code"], False
    if command == "ASSIGN":
        err = exact_keys(args, ("quest", "member"))
        if err is not None:
            return None, err, False
        quest_id, err = decode_token(args["quest"], 16)
        member_id, err2 = decode_token(args["member"], 16)
        if err or err2:
            return None, err or err2, False
        data = engine.assign_member(quest_id, member_id)
        return data["lines"], data["code"], False
    if command == "ADVANCE":
        err = exact_keys(args, ("quest", "points"))
        if err is not None:
            return None, err, False
        quest_id, err = decode_token(args["quest"], 16)
        points, err2 = decode_int(args["points"], 1, 100)
        if err or err2:
            return None, err or err2, False
        data = engine.advance_quest(quest_id, points)
        return data["lines"], data["code"], False
    if command == "ROLLBACK":
        err = exact_keys(args, ("steps",))
        if err is not None:
            return None, err, False
        steps, err = decode_int(args["steps"], 1, 8)
        if err is not None:
            return None, err, False
        data = engine.rollback(steps)
        return data["lines"], data["code"], False
    if command == "REPORT":
        lines, err = handle_report(engine, args)
        return lines, err, False
    return None, "UNKNOWN_CMD", False


def run():
    """Process stdin until EOF or a clean EXIT/QUIT command."""
    engine = OperationEngine()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        parsed = split_command(line)
        if parsed is None or parsed["error"] is not None:
            emit_error("SYNTAX")
            continue
        command, args = parsed["cmd"], parsed["args"]
        if command in ("EXIT", "QUIT"):
            if args:
                emit_error("SYNTAX")
                continue
            print("BYE")
            break
        lines, error, stop = dispatch(engine, command, args)
        if error is not None:
            emit_error(error)
        else:
            for item in lines:
                print(item)
        if stop:
            break


if __name__ == "__main__":
    run()
