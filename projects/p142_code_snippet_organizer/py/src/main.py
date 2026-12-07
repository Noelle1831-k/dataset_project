"""Command router and stdin-to-stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def emit(lines):
    for line in lines:
        print(line)


def handle_find(catalog, tokens):
    if len(tokens) != 5:
        return ["ERR SYNTAX"]
    lang, tag = tokens[1], tokens[2]
    if lang != "*" and not parser.valid_lang(lang):
        return ["ERR LANG"]
    if tag != "*" and not parser.valid_tag(tag):
        return ["ERR TAGS"]
    low = parser.parse_bound(tokens[3])
    high = parser.parse_bound(tokens[4])
    if low is None or high is None or low > high:
        return ["ERR RANGE"]
    rows = query.search_items(catalog, lang, tag, low, high)
    return query.format_search(rows)


def dispatch(catalog, engine, tokens):
    cmd = tokens[0]
    if cmd == "ADD":
        if len(tokens) != 6:
            return ["ERR SYNTAX"]
        sid, lang = tokens[1], tokens[2]
        if not parser.valid_id(sid):
            return ["ERR ID"]
        if not parser.valid_lang(lang):
            return ["ERR LANG"]
        size = parser.parse_size(tokens[3])
        if size is None:
            return ["ERR SIZE"]
        score = parser.parse_score(tokens[4])
        if score is None:
            return ["ERR SCORE"]
        tags = parser.parse_tags(tokens[5])
        if tags is None:
            return ["ERR TAGS"]
        return mutations.add_item(catalog, engine, sid, lang, size, score, tags)
    if cmd == "MOD":
        if len(tokens) != 5:
            return ["ERR SYNTAX"]
        sid = tokens[1]
        if not parser.valid_id(sid):
            return ["ERR ID"]
        size = parser.parse_size(tokens[2])
        if size is None:
            return ["ERR SIZE"]
        score = parser.parse_score(tokens[3])
        if score is None:
            return ["ERR SCORE"]
        tags = parser.parse_tags(tokens[4])
        if tags is None:
            return ["ERR TAGS"]
        return mutations.modify_item(catalog, engine, sid, size, score, tags)
    if cmd == "USE" or cmd == "DROP":
        if len(tokens) != 2:
            return ["ERR SYNTAX"]
        sid = tokens[1]
        if not parser.valid_id(sid):
            return ["ERR ID"]
        if cmd == "USE":
            return mutations.use_item(catalog, engine, sid)
        return mutations.drop_item(catalog, engine, sid)
    if cmd == "FIND":
        return handle_find(catalog, tokens)
    if cmd == "RANK":
        if len(tokens) != 3:
            return ["ERR SYNTAX"]
        tag = tokens[1]
        if tag != "*" and not parser.valid_tag(tag):
            return ["ERR TAGS"]
        limit = parser.parse_k(tokens[2])
        if limit is None:
            return ["ERR K"]
        rows = ranking.rank_items(catalog, tag, limit)
        return ranking.format_rank(rows)
    if cmd == "STAT":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        return [analytics.format_stats(analytics.catalog_stats(catalog))]
    if cmd == "UNDO":
        if len(tokens) != 1:
            return ["ERR SYNTAX"]
        action = engine.undo(catalog)
        if action is None:
            return ["ERR EMPTY"]
        return ["OK UNDO {}".format(action)]
    return ["ERR CMD"]


def run(infile):
    catalog = store.Store()
    engine = history.History()
    for line in infile:
        tokens = parser.tokenize(line)
        if not tokens:
            continue
        if tokens[0] == "QUIT":
            break
        emit(dispatch(catalog, engine, tokens))
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
