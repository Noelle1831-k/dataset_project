"""Command router and stdin -> stdout execution loop."""
import sys

import analytics
import mutations
import query
import history
import ranking
from parser import is_valid_category, is_valid_id, parse_int, split_tokens
from store import Store


def handle_trend(store, tokens):
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    limit = parse_int(tokens[1])
    if limit is None:
        return ["ERR BAD_NUM"]
    if limit < 1:
        return ["ERR BAD_K"]
    items = ranking.top_k(store, limit)
    out = ["TREND %d" % len(items)]
    index = 1
    for article in items:
        out.append("%d %s %d" % (index, article.ident,
                                 ranking.score_of(article, store.clock)))
        index += 1
    return out


def handle_list(store, tokens):
    if len(tokens) != 3:
        return ["ERR BAD_ARGS"]
    category = tokens[1]
    if category != "*" and not is_valid_category(category):
        return ["ERR BAD_CATEGORY"]
    floor = parse_int(tokens[2])
    if floor is None:
        return ["ERR BAD_NUM"]
    picked = query.list_articles(store, category, floor)
    out = ["LIST %d" % len(picked)]
    index = 1
    for score, ident in picked:
        out.append("%d %s %d" % (index, ident, score))
        index += 1
    return out


def handle_score(store, tokens):
    if len(tokens) != 2:
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not is_valid_id(ident):
        return ["ERR BAD_ID"]
    article = store.get(ident)
    if article is None:
        return ["ERR NO_ID"]
    age = store.clock - article.created_at
    if age < 0:
        age = 0
    return ["SCORE %s %d %d %d %d %d %s"
            % (ident, ranking.score_of(article, store.clock), article.views,
               article.sentiment, article.reactions, age, article.category)]


def handle_relate(store, tokens):
    if len(tokens) != 3:
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not is_valid_id(ident):
        return ["ERR BAD_ID"]
    if store.get(ident) is None:
        return ["ERR NO_ID"]
    limit = parse_int(tokens[2])
    if limit is None:
        return ["ERR BAD_NUM"]
    if limit < 1:
        return ["ERR BAD_K"]
    picked = query.relate(store, ident, limit)
    out = ["RELATE %d" % len(picked)]
    index = 1
    for share, other in picked:
        out.append("%d %s %d" % (index, other, share))
        index += 1
    return out


def dispatch(store, frames, line):
    tokens = split_tokens(line)
    if not tokens:
        return []
    command = tokens[0].upper()
    if command == "ADD":
        return mutations.cmd_add(store, frames, tokens)
    if command == "VIEW":
        return mutations.cmd_view(store, frames, tokens)
    if command == "REACT":
        return mutations.cmd_react(store, frames, tokens)
    if command == "DEL":
        return mutations.cmd_del(store, frames, tokens)
    if command == "TREND":
        return handle_trend(store, tokens)
    if command == "LIST":
        return handle_list(store, tokens)
    if command == "SCORE":
        return handle_score(store, tokens)
    if command == "RELATE":
        return handle_relate(store, tokens)
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        return [analytics.stats_line(store)]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR BAD_ARGS"]
        frame = history.undo_last(store, frames)
        if frame is None:
            return ["ERR EMPTY_HISTORY"]
        return ["UNDO %s %s" % (frame.op, frame.snapshot.ident)]
    return ["ERR BAD_CMD"]


def main():
    store = Store()
    frames = []
    for raw in sys.stdin:
        tokens = split_tokens(raw)
        if tokens and tokens[0].upper() == "QUIT":
            break
        for line in dispatch(store, frames, raw):
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
