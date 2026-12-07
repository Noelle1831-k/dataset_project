"""Storytime Fun command router and stdin/stdout loop."""
import sys
from domain import valid_ident
from journal import JournalLog
from lexer import decode_pairs, missing, parse_int, split_line
from metrics import build_report, format_rank, format_story
from ops import OperationEngine, accepted_keys
from registry import Repository
from search import filter_stories, leaderboard, parse_filter

COMMANDS = {"REGISTER", "UPDATE", "REMOVE", "RATE", "ROLLBACK",
            "FILTER", "LEADERBOARD", "REPORT", "INSPECT", "EXIT"}


def handle_query(command, pairs, engine, repo):
    if command == "FILTER":
        criteria = parse_filter(pairs)
        if criteria is None:
            return ["ERR BAD_ARG"]
        matches = filter_stories(repo.all_stories(), **criteria)
        lines = [f"FILTER count={len(matches)}"]
        return lines + [format_story(story) for story in matches]
    if command == "LEADERBOARD":
        limit = 5
        if "limit" in pairs:
            limit = parse_int(pairs["limit"])
            if limit is None or not 1 <= limit <= 100:
                return ["ERR BAD_ARG"]
        rows = leaderboard(repo.all_stories(), limit)
        lines = [f"LEADERBOARD count={len(rows)}"]
        return lines + [format_rank(index + 1, story)
                        for index, story in enumerate(rows)]
    if command == "REPORT":
        return [build_report(repo.all_stories())]
    if command == "INSPECT":
        if missing(pairs, "id"):
            return ["ERR BAD_ARG"]
        story = repo.get(pairs["id"])
        return ["ERR NOT_FOUND"] if story is None else [
            format_story(story, "INSPECT")]
    return None


def dispatch(parts, engine, repo):
    command = parts[0].upper()
    if command not in COMMANDS:
        return ["ERR SYNTAX"], False
    pairs = decode_pairs(parts[1:])
    if pairs is None or not accepted_keys(command, pairs):
        return ["ERR SYNTAX"], False
    if command == "EXIT":
        return ["BYE"], True
    if command == "REGISTER":
        return engine.register(pairs), False
    if command == "UPDATE":
        return engine.update(pairs), False
    if command == "REMOVE":
        return engine.remove(pairs), False
    if command == "RATE":
        return engine.rate(pairs), False
    if command == "ROLLBACK":
        return engine.rollback(pairs), False
    lines = handle_query(command, pairs, engine, repo)
    return (lines if lines is not None else ["ERR SYNTAX"]), False


def run(stream):
    repo = Repository()
    engine = OperationEngine(repo, JournalLog())
    stop = False
    for raw in stream:
        parts = split_line(raw)
        if parts is None:
            print("ERR SYNTAX")
            continue
        if not parts:
            continue
        lines, stop = dispatch(parts, engine, repo)
        for line in lines:
            print(line)
        if stop:
            break
    if not stop:
        print("BYE")


if __name__ == "__main__":
    run(sys.stdin)
