"""Command dispatcher and the stdin -> stdout execution loop."""
import sys

import analytics
import history as hist_mod
import mutations
import parser
import query
import ranking
from parser import format_err, tokenize

KNOWN = ("INIT", "BUILD", "UPGRADE", "DEMOLISH", "STEP", "UNDO", "QUERY",
         "LIST", "RANK", "STATS", "QUIT")
MUTATING = ("BUILD", "UPGRADE", "DEMOLISH", "STEP")


def apply_mutation(city, hist, cmd, args):
    """Run one state-changing verb, discarding the frame when it fails."""
    hist.record(city)
    if cmd == "BUILD":
        text = mutations.do_build(city, args)
    elif cmd == "UPGRADE":
        text = mutations.do_upgrade(city, args)
    elif cmd == "DEMOLISH":
        text = mutations.do_demolish(city, args)
    else:
        text = mutations.do_step(city, args)
    if text[:4] == "ERR ":
        hist.rollback(city)
    return text


def dispatch(city, hist, tokens):
    """Handle a single non-empty protocol line; may replace the city."""
    cmd = tokens[0]
    args = tokens[1:]
    if cmd not in KNOWN:
        return city, format_err("CMD")
    if cmd == "QUIT":
        return city, None
    if cmd == "INIT":
        new_city, text = mutations.do_init(args)
        if new_city is not None:
            city = new_city
            hist.clear()
        return city, text
    if city is None:
        return city, format_err("STATE")
    if cmd in MUTATING:
        return city, apply_mutation(city, hist, cmd, args)
    if cmd == "UNDO":
        if not hist.rollback(city):
            return city, format_err("UNDO")
        return city, "OK UNDO " + str(city.tick) + " " + str(city.count())
    if cmd == "QUERY":
        return city, query.do_query(city, args)
    if cmd == "LIST":
        return city, query.do_list(city, args)
    if cmd == "RANK":
        return city, ranking.do_rank(city, args)
    return city, analytics.do_stats(city, None)


def run(stream):
    """Consume the protocol until EOF or QUIT, printing every response."""
    city = None
    hist = hist_mod.make_history()
    for raw in stream:
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = tokenize(line)
        city, text = dispatch(city, hist, tokens)
        if text is None:
            break
        sys.stdout.write(text + "\n")
    sys.stdout.flush()


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
