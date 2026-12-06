"""Command router and stdin-to-stdout loop for the music key finder."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import Store


def dispatch(tokens, store, journal):
    """Execute one tokenized command and return its output lines."""
    command = tokens[0]
    if command == "ADD" or command == "UPDATE":
        if len(tokens) < 3:
            return ["ERR ARG"]
        ident = parser.parse_positive(tokens[1])
        if ident is None:
            return ["ERR ARG"]
        notes = parser.parse_notes(tokens[2:])
        if notes is None:
            return ["ERR NOTE"]
        if command == "ADD":
            error = mutations.add_session(store, journal, ident, notes)
        else:
            error = mutations.update_session(store, journal, ident, notes)
        if error is not None:
            return ["ERR " + error]
        return ["OK %s %d %d" % (command, ident, len(notes))]
    if command == "DELETE":
        if len(tokens) != 2:
            return ["ERR ARG"]
        ident = parser.parse_positive(tokens[1])
        if ident is None:
            return ["ERR ARG"]
        error = mutations.delete_session(store, journal, ident)
        if error is not None:
            return ["ERR " + error]
        return ["OK DELETE %d" % ident]
    if command == "FIND":
        if len(tokens) != 2:
            return ["ERR ARG"]
        ident = parser.parse_positive(tokens[1])
        if ident is None:
            return ["ERR ARG"]
        session = query.lookup(store, ident)
        if session is None:
            return ["ERR NO_ID"]
        result = ranking.analyze(session.notes)
        return ["KEY " + ranking.format_key(result)]
    if command == "RANK":
        if len(tokens) != 2:
            return ["ERR ARG"]
        limit = parser.parse_positive(tokens[1])
        if limit is None:
            return ["ERR ARG"]
        ranked = ranking.rank_collections(store, limit)
        lines = ["RANK %d" % len(ranked)]
        position = 1
        for item in ranked:
            lines.append(
                "ITEM %d %d %s %s %d"
                % (
                    position,
                    item["id"],
                    parser.pitch_name(item["tonic"]),
                    item["mode"],
                    item["confidence"],
                )
            )
            position += 1
        return lines
    if command == "STATS":
        if len(tokens) != 1:
            return ["ERR ARG"]
        return [analytics.stats_line(analytics.statistics(store))]
    if command == "UNDO":
        if len(tokens) != 1:
            return ["ERR ARG"]
        undone = history.undo(journal, store)
        if undone is None:
            return ["ERR NO_UNDO"]
        action, ident = undone
        return ["UNDO %s %d %d" % (action, ident, store.count())]
    return ["ERR CMD"]


def main():
    """Read commands until EOF or QUIT."""
    store = Store()
    journal = []
    data = sys.stdin.read()
    for raw in data.splitlines():
        line = raw.strip()
        if line == "":
            continue
        tokens = line.split()
        if tokens[0] == "QUIT":
            break
        for output in dispatch(tokens, store, journal):
            print(output)
    return 0


if __name__ == "__main__":
    sys.exit(main())
