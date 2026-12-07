"""Stdin-to-stdout command router for the deterministic password engine."""

import sys

from analytics import Stats, analyze_password
from history import History
from mutations import add_profile, delete_profile, generate_passwords, update_profile
from parser import (
    classes_text,
    parse_classes,
    parse_flag,
    parse_int,
    tokenize,
    valid_name,
    valid_password,
)
from query import filtered, format_item
from ranking import capacity, ranked
from store import MAX_PROFILES, Store


def handle_add(store, history, tokens):
    if len(tokens) != 5:
        print("ERR SYNTAX")
        return
    name = tokens[1]
    length = parse_int(tokens[2])
    mask = parse_classes(tokens[3])
    flag = parse_flag(tokens[4])
    if not valid_name(name):
        print("ERR NAME")
    elif length is None or length < 4 or length > 128:
        print("ERR LENGTH")
    elif mask is None:
        print("ERR CLASSES")
    elif flag is None:
        print("ERR FLAG")
    else:
        error = add_profile(store, history, name, length, mask, flag)
        print(error if error is not None else "OK ADD " + name)


def handle_update(store, history, tokens):
    if len(tokens) != 5:
        print("ERR SYNTAX")
        return
    name = tokens[1]
    length = parse_int(tokens[2])
    mask = parse_classes(tokens[3])
    flag = parse_flag(tokens[4])
    if not valid_name(name):
        print("ERR NAME")
    elif length is None or length < 4 or length > 128:
        print("ERR LENGTH")
    elif mask is None:
        print("ERR CLASSES")
    elif flag is None:
        print("ERR FLAG")
    else:
        error = update_profile(store, history, name, length, mask, flag)
        print(error if error is not None else "OK UPDATE " + name)


def handle_generate(store, tokens, stats):
    if len(tokens) != 3:
        print("ERR SYNTAX")
        return
    name = tokens[1]
    count = parse_int(tokens[2])
    if not valid_name(name):
        print("ERR NAME")
    elif count is None or count < 1 or count > 50:
        print("ERR COUNT")
    else:
        passwords, error = generate_passwords(store, name, count, stats)
        if error is not None:
            print(error)
        else:
            for password in passwords:
                print("PASS %s %s" % (name, password))
            print("OK GEN %s %d" % (name, count))


def handle_list(store, tokens):
    if len(tokens) > 2:
        print("ERR SYNTAX")
        return
    mode = "all" if len(tokens) == 1 else tokens[1]
    if mode not in ("all", "u", "l", "d", "s", "clean"):
        print("ERR ARG")
        return
    items = filtered(store, mode)
    for profile in items:
        print(format_item(profile))
    print("OK LIST %d" % len(items))


def handle_rank(store, tokens):
    if len(tokens) != 2:
        print("ERR SYNTAX")
        return
    limit = parse_int(tokens[1])
    if limit is None or limit < 1 or limit > MAX_PROFILES:
        print("ERR COUNT")
        return
    items = ranked(store, limit)
    position = 1
    for profile in items:
        print("RANK %d %s %d" % (position, profile.name, capacity(profile)))
        position += 1
    print("OK RANK %d" % len(items))


def handle_stats(store, stats, tokens):
    if len(tokens) != 1:
        print("ERR SYNTAX")
        return
    values = stats.summary(len(store.profiles))
    print(
        "STATS profiles=%d generated=%d mean_len=%d median_len=%d min_score=%d max_score=%d"
        % values
    )


def handle_undo(store, history, tokens):
    if len(tokens) != 1:
        print("ERR SYNTAX")
        return
    snapshot = history.undo(store)
    if snapshot is None:
        print("ERR EMPTY")
    else:
        print("UNDO %s %s" % (snapshot.action, snapshot.name))


def dispatch(store, history, stats, line):
    tokens = tokenize(line)
    if len(tokens) == 0:
        return True
    command = tokens[0]
    if command == "QUIT":
        if len(tokens) != 1:
            print("ERR SYNTAX")
            return True
        return False
    if command == "SEED":
        if len(tokens) != 2:
            print("ERR SYNTAX")
        else:
            seed = parse_int(tokens[1])
            if seed is None or seed < 1 or seed > 2147483647:
                print("ERR SEED")
            else:
                store.reset_seed(seed)
                print("OK SEED %d" % seed)
    elif command == "ADD":
        handle_add(store, history, tokens)
    elif command == "UPDATE":
        handle_update(store, history, tokens)
    elif command == "DEL":
        if len(tokens) != 2:
            print("ERR SYNTAX")
        elif not valid_name(tokens[1]):
            print("ERR NAME")
        else:
            error = delete_profile(store, history, tokens[1])
            print(error if error is not None else "OK DEL " + tokens[1])
    elif command == "GEN":
        handle_generate(store, tokens, stats)
    elif command == "CHECK":
        if len(tokens) != 2:
            print("ERR SYNTAX")
        elif not valid_password(tokens[1]):
            print("ERR PASSWORD")
        else:
            info = analyze_password(tokens[1])
            print(
                "CHECK %d %d %d %d"
                % (info["score"], info["classes"], info["unique"], info["ambiguous"])
            )
    elif command == "LIST":
        handle_list(store, tokens)
    elif command == "RANK":
        handle_rank(store, tokens)
    elif command == "STATS":
        handle_stats(store, stats, tokens)
    elif command == "UNDO":
        handle_undo(store, history, tokens)
    else:
        print("ERR UNKNOWN")
    return True


def main():
    store = Store()
    history = History()
    stats = Stats()
    for line in sys.stdin:
        if not dispatch(store, history, stats, line):
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
