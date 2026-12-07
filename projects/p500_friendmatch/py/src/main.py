"""FriendMatch stdin/stdout command dispatcher."""
import sys
from analytics import compute_stats, format_stats
from history import History, perform_undo
from mutations import add_profile, delete_profile, update_profile
from parser import parse_id, parse_int, parse_interests, tokenize
from query import search_candidates
from ranking import rank_matches, rank_search
from store import Store


def handle_match(store, tokens):
    if len(tokens) != 2:
        return ["ERR ARG"]
    profile_id = parse_id(tokens[0])
    limit = parse_int(tokens[1])
    if profile_id is None:
        return ["ERR ID"]
    if limit is None or limit < 1 or limit > 10:
        return ["ERR K"]
    target = store.get(profile_id)
    if target is None:
        return ["ERR NO_USER"]
    rows = rank_matches(store, target, limit)
    lines = ["MATCH {} {}".format(profile_id, len(rows))]
    for index, row in enumerate(rows, 1):
        lines.append("M {} {} {} {} {} {}".format(
            index, row["id"], row["score"], row["shared"],
            row["same_city"], row["age_gap"]))
    lines.append("END")
    return lines


def handle_search(store, tokens):
    if len(tokens) != 3:
        return ["ERR ARG"]
    tags = parse_interests(tokens[0])
    min_age = parse_int(tokens[1])
    max_age = parse_int(tokens[2])
    if tags is None:
        return ["ERR INTERESTS"]
    if min_age is None or max_age is None or min_age < 0 or max_age > 120:
        return ["ERR RANGE"]
    if min_age > max_age:
        return ["ERR RANGE"]
    rows = rank_search(search_candidates(store, tags, min_age, max_age))
    lines = ["SEARCH {}".format(len(rows))]
    for index, row in enumerate(rows, 1):
        lines.append("S {} {} {} {} {}".format(
            index, row["id"], row["shared"], row["age"], row["city"]))
    lines.append("END")
    return lines


def dispatch(line, store, history):
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0]
    args = tokens[1:]
    if command == "QUIT":
        if len(args) != 0:
            return ["ERR ARG"], False
        return [], True
    if command == "ADD":
        return [add_profile(store, history, args)], False
    if command == "UPDATE":
        return [update_profile(store, history, args)], False
    if command == "DELETE":
        return [delete_profile(store, history, args)], False
    if command == "MATCH":
        return handle_match(store, args), False
    if command == "SEARCH":
        return handle_search(store, args), False
    if command == "UNDO":
        if len(args) != 0:
            return ["ERR ARG"], False
        return [perform_undo(history, store)], False
    if command == "STATS":
        if len(args) != 0:
            return ["ERR ARG"], False
        return [format_stats(compute_stats(store))], False
    return ["ERR CMD"], False


def run():
    store = Store()
    history = History()
    for line in sys.stdin:
        output, should_quit = dispatch(line, store, history)
        for text in output:
            print(text)
        if should_quit:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
