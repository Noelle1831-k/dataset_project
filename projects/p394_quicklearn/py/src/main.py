"""QuickLearn stdin/stdout command dispatcher."""

import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import parser
import store as store_mod
import mutations
import history
import ranking
import analytics

MAX_CARDS = store_mod.MAX_CARDS


def cmd_add(store, hist, tokens):
    if len(tokens) < 7:
        return ["ERR SYNTAX"]
    cid = parser.parse_id(tokens[1])
    category = parser.parse_category(tokens[2])
    difficulty = parser.parse_range(tokens[3], 1, 5)
    minutes = parser.parse_range(tokens[4], 1, 1440)
    score = parser.parse_range(tokens[5], 0, 100)
    title = parser.join_title(tokens, 6)
    if cid is None or category is None:
        return ["ERR ARG"]
    if difficulty is None or minutes is None or score is None:
        return ["ERR ARG"]
    if not mutations.validate_title(title):
        return ["ERR ARG"]
    if store.find(cid) is not None:
        return ["ERR DUP"]
    if store.count() >= MAX_CARDS:
        return ["ERR CAP"]
    hist.push(store.cards)
    return [mutations.add_card(store, cid, category, difficulty,
                               minutes, score, title)]


def cmd_upd(store, hist, tokens):
    if len(tokens) < 5:
        return ["ERR SYNTAX"]
    cid = parser.parse_id(tokens[1])
    difficulty = parser.parse_range(tokens[2], 1, 5)
    minutes = parser.parse_range(tokens[3], 1, 1440)
    score = parser.parse_range(tokens[4], 0, 100)
    if cid is None or difficulty is None:
        return ["ERR ARG"]
    if minutes is None or score is None:
        return ["ERR ARG"]
    title = None
    if len(tokens) >= 6:
        title = parser.join_title(tokens, 5)
        if not mutations.validate_title(title):
            return ["ERR ARG"]
    if store.find(cid) is None:
        return ["ERR MISSING"]
    hist.push(store.cards)
    return [mutations.update_card(store, cid, difficulty, minutes,
                                  score, title)]


def cmd_del(store, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    cid = parser.parse_id(tokens[1])
    if cid is None:
        return ["ERR ARG"]
    if store.find(cid) is None:
        return ["ERR MISSING"]
    hist.push(store.cards)
    return [mutations.delete_card(store, cid)]


def cmd_top(store, hist, tokens):
    if len(tokens) < 3 or len(tokens) > 4:
        return ["ERR SYNTAX"]
    k = parser.parse_range(tokens[1], 1, ranking.K_LIMIT)
    if k is None:
        return ["ERR ARG"]
    category = tokens[2]
    if category != "*":
        category = parser.parse_category(category)
        if category is None:
            return ["ERR ARG"]
    min_score = 0
    if len(tokens) == 4:
        min_score = parser.parse_range(tokens[3], 0, 100)
        if min_score is None:
            return ["ERR ARG"]
    picked = ranking.top_cards(store, k, category, min_score)
    lines = ["TOP " + str(len(picked))]
    pos = 1
    for card in picked:
        lines.append("CARD " + str(pos) + " " + card.cid + " "
                     + str(card.score) + " " + str(card.minutes) + " "
                     + card.category)
        pos += 1
    return lines


def cmd_plan(store, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    budget = parser.parse_range(tokens[1], 1, 100000)
    if budget is None:
        return ["ERR ARG"]
    picks, used, total = ranking.build_plan(store, budget)
    lines = ["PLAN " + str(used) + " " + str(total) + " " + str(len(picks))]
    for card in picks:
        lines.append("PICK " + card.cid + " " + str(card.minutes)
                     + " " + str(card.score))
    return lines


def cmd_stats(store, hist, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    return analytics.render_stats(store)


def cmd_undo(store, hist, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    snapshot = hist.pop()
    if snapshot is None:
        return ["ERR EMPTY"]
    store.restore(snapshot)
    return ["OK UNDO " + str(store.count())]


def dispatch(store, hist, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        return cmd_add(store, hist, tokens)
    if cmd == "UPD":
        return cmd_upd(store, hist, tokens)
    if cmd == "DEL":
        return cmd_del(store, hist, tokens)
    if cmd == "TOP":
        return cmd_top(store, hist, tokens)
    if cmd == "PLAN":
        return cmd_plan(store, hist, tokens)
    if cmd == "STATS":
        return cmd_stats(store, hist, tokens)
    if cmd == "UNDO":
        return cmd_undo(store, hist, tokens)
    return ["ERR CMD"]


def main():
    store = store_mod.Store()
    hist = history.History()
    while True:
        raw = sys.stdin.readline()
        if raw == "":
            break
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = parser.tokenize(line)
        if len(tokens) == 0:
            continue
        if tokens[0] == "QUIT":
            break
        lines = dispatch(store, hist, tokens)
        for out in lines:
            print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
