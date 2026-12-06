"""Command router and stdin to stdout execution loop."""

import sys

from parser import tokenize, is_uid, is_name, skill_index, parse_int, in_range
from store import Store
from history import History
from mutations import create_user, apply_score, apply_log, set_goal, delete_user
from ranking import top_users, format_rank
from analytics import stats_report

ERR_CMD = "ERR CMD"
ERR_ARG = "ERR ARG"
ERR_SYNTAX = "ERR SYNTAX"
ERR_RANGE = "ERR RANGE"
ERR_NO_USER = "ERR NO_USER"
ERR_DUP_USER = "ERR DUP_USER"

STOP_WORDS = ("QUIT", "quit", "EOF")


def handle_user(store, history, tokens, out):
    if len(tokens) != 3:
        out.append(ERR_ARG)
        return
    uid = tokens[1]
    name = tokens[2]
    if not is_uid(uid) or not is_name(name):
        out.append(ERR_SYNTAX)
        return
    err = create_user(store, history, uid, name)
    if err is not None:
        out.append(err)
        return
    out.append("OK USER " + uid)


def handle_score(store, history, tokens, out):
    if len(tokens) != 4:
        out.append(ERR_ARG)
        return
    uid = tokens[1]
    if not is_uid(uid):
        out.append(ERR_SYNTAX)
        return
    skill = skill_index(tokens[2])
    if skill < 0:
        out.append(ERR_SYNTAX)
        return
    delta = parse_int(tokens[3])
    if delta is None:
        out.append(ERR_SYNTAX)
        return
    if not in_range(delta, -100, 100):
        out.append(ERR_RANGE)
        return
    err, value = apply_score(store, history, uid, skill, delta)
    if err is not None:
        out.append(err)
        return
    out.append("OK SCORE " + uid + " " + tokens[2] + " " + str(value))


def handle_log(store, history, tokens, out):
    if len(tokens) != 4:
        out.append(ERR_ARG)
        return
    uid = tokens[1]
    if not is_uid(uid):
        out.append(ERR_SYNTAX)
        return
    skill = skill_index(tokens[2])
    if skill < 0:
        out.append(ERR_SYNTAX)
        return
    minutes = parse_int(tokens[3])
    if minutes is None:
        out.append(ERR_SYNTAX)
        return
    if not in_range(minutes, 1, 600):
        out.append(ERR_RANGE)
        return
    err, value = apply_log(store, history, uid, skill, minutes)
    if err is not None:
        out.append(err)
        return
    out.append("OK LOG " + uid + " " + tokens[2] + " " + str(value))


def handle_goal(store, history, tokens, out):
    if len(tokens) != 4:
        out.append(ERR_ARG)
        return
    uid = tokens[1]
    if not is_uid(uid):
        out.append(ERR_SYNTAX)
        return
    skill = skill_index(tokens[2])
    if skill < 0:
        out.append(ERR_SYNTAX)
        return
    target = parse_int(tokens[3])
    if target is None:
        out.append(ERR_SYNTAX)
        return
    if not in_range(target, 0, 1000):
        out.append(ERR_RANGE)
        return
    err = set_goal(store, history, uid, skill, target)
    if err is not None:
        out.append(err)
        return
    out.append("OK GOAL " + uid + " " + tokens[2] + " " + str(target))


def handle_del(store, history, tokens, out):
    if len(tokens) != 2:
        out.append(ERR_ARG)
        return
    uid = tokens[1]
    if not is_uid(uid):
        out.append(ERR_SYNTAX)
        return
    err, name = delete_user(store, history, uid)
    if err is not None:
        out.append(err)
        return
    out.append("OK DEL " + uid + " " + name)


def handle_undo(store, history, tokens, out):
    if len(tokens) != 2:
        out.append(ERR_ARG)
        return
    count = parse_int(tokens[1])
    if count is None:
        out.append(ERR_SYNTAX)
        return
    if not in_range(count, 1, 100):
        out.append(ERR_RANGE)
        return
    done = history.undo(store, count)
    out.append("OK UNDO " + str(done))


def handle_top(store, history, tokens, out):
    if len(tokens) != 3:
        out.append(ERR_ARG)
        return
    limit = parse_int(tokens[1])
    if limit is None:
        out.append(ERR_SYNTAX)
        return
    if not in_range(limit, 1, 100):
        out.append(ERR_RANGE)
        return
    skill = skill_index(tokens[2])
    if skill < 0:
        out.append(ERR_SYNTAX)
        return
    if store.count() == 0:
        out.append("EMPTY")
        return
    ranked = top_users(store, skill, limit)
    rank = 1
    for user in ranked:
        out.append(format_rank(rank, user, skill))
        rank += 1


def handle_stats(store, history, tokens, out):
    if len(tokens) != 1:
        out.append(ERR_ARG)
        return
    for line in stats_report(store, history.depth()):
        out.append(line)


def dispatch(store, history, tokens, out):
    """Route one tokenised command; unknown verbs fail soft."""
    verb = tokens[0]
    if verb == "USER":
        handle_user(store, history, tokens, out)
    elif verb == "SCORE":
        handle_score(store, history, tokens, out)
    elif verb == "LOG":
        handle_log(store, history, tokens, out)
    elif verb == "GOAL":
        handle_goal(store, history, tokens, out)
    elif verb == "DEL":
        handle_del(store, history, tokens, out)
    elif verb == "UNDO":
        handle_undo(store, history, tokens, out)
    elif verb == "TOP":
        handle_top(store, history, tokens, out)
    elif verb == "STATS":
        handle_stats(store, history, tokens, out)
    else:
        out.append(ERR_CMD)


def run(lines):
    """Execute a batch of raw input lines and return stdout lines."""
    store = Store()
    history = History()
    out = []
    for raw in lines:
        tokens = tokenize(raw)
        if len(tokens) == 0:
            continue
        if tokens[0] in STOP_WORDS:
            break
        dispatch(store, history, tokens, out)
    return out


def main():
    data = sys.stdin.read().splitlines()
    for line in run(data):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
