"""CustomFit stdin/stdout command dispatcher."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store as storelib


def show_error(code):
    print("ERR " + code)


def run_profile(store, args):
    spec, err = parser.parse_profile(args)
    if err is not None:
        show_error(err)
        return
    uid, err = mutations.save_profile(store, spec)
    if err is not None:
        show_error(err)
        return
    print("OK PROFILE " + uid)


def run_add(store, args):
    spec, err = parser.parse_add(args)
    if err is not None:
        show_error(err)
        return
    eid, err = mutations.add_exercise(store, spec)
    if err is not None:
        show_error(err)
        return
    print("OK ADD " + eid)


def run_plan(store, args):
    if len(args) != 1:
        show_error("ARG_COUNT")
        return
    if not parser.valid_id(args[0]):
        show_error("INVALID_ID")
        return
    profile, err = storelib.require_profile(store, args[0])
    if err is not None:
        show_error(err)
        return
    plan = ranking.plan_for_profile(store, args[0], profile)
    header = "PLAN " + args[0] + " " + str(len(plan["items"])) + " " + str(plan["total"])
    header += " " + str(plan["rest_days"])
    print(header)
    for item in plan["items"]:
        print("ITEM " + item["eid"] + " " + str(item["duration"]))
    print("END")


def run_log(store, args):
    spec, err = parser.parse_log(args)
    if err is not None:
        show_error(err)
        return
    log, err = mutations.log_session(store, spec)
    if err is not None:
        show_error(err)
        return
    print("OK LOG " + log["uid"] + " " + log["eid"] + " " + str(log["day"]))


def run_undo(store, args):
    if len(args) != 0:
        show_error("ARG_COUNT")
        return
    kind, err = history.undo_last(store)
    if err is not None:
        show_error(err)
        return
    print("OK UNDO " + kind)


def run_list(store, args):
    spec, err = parser.parse_query(args)
    if err is not None:
        show_error(err)
        return
    profile, err = storelib.require_profile(store, spec["uid"])
    if err is not None:
        show_error(err)
        return
    result = query.list_sessions(store, profile["uid"], spec["category"])
    print("LIST " + spec["uid"] + " " + str(len(result["items"])) + " " + str(result["total"]))
    for item in result["items"]:
        print("ITEM " + str(item["day"]) + " " + item["eid"] + " " + str(item["minutes"]))
    print("END")


def run_stats(store, args):
    if len(args) != 1:
        show_error("ARG_COUNT")
        return
    if not parser.valid_id(args[0]):
        show_error("INVALID_ID")
        return
    profile, err = storelib.require_profile(store, args[0])
    if err is not None:
        show_error(err)
        return
    stats = analytics.compute_stats(store, profile["uid"])
    line = "STATS " + stats["uid"] + " " + str(stats["sessions"]) + " " + str(stats["total"])
    line += " " + str(stats["average"]) + " " + str(stats["streak"])
    line += " " + str(stats["active_days"])
    print(line)
    cats = stats["categories"]
    print("CAT " + str(cats["strength"]) + " " + str(cats["cardio"]) + " " + str(cats["mobility"]))
    print("FAV " + stats["favorite_eid"] + " " + str(stats["favorite_minutes"]))
    print("END")


def dispatch(store, command, args):
    if command == "PROFILE":
        run_profile(store, args)
    elif command == "ADD":
        run_add(store, args)
    elif command == "PLAN":
        run_plan(store, args)
    elif command == "LOG":
        run_log(store, args)
    elif command == "UNDO":
        run_undo(store, args)
    elif command == "LIST":
        run_list(store, args)
    elif command == "STATS":
        run_stats(store, args)
    else:
        show_error("UNKNOWN_COMMAND")


def main():
    store = storelib.make_store()
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if len(tokens) == 0:
            continue
        command = tokens[0]
        args = tokens[1:]
        if command == "QUIT":
            if len(args) == 0:
                break
            show_error("ARG_COUNT")
            continue
        dispatch(store, command, args)


if __name__ == "__main__":
    main()
