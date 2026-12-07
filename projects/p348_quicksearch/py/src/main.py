"""QuickSearch command dispatcher and stdin/stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
from store import new_store


def run_search(state, tokens, out):
    """Validate SEARCH, filter books and emit ranked result lines."""
    if len(tokens) != 2:
        out.append("ERR ARGS")
        return
    term = parser.text_field(tokens[1], 200)
    if term is None:
        out.append("ERR FIELD")
        return
    matches = query.search_matches(state, term)
    if not matches:
        out.append("NONE")
        return
    for book, relevance in ranking.sort_search(matches):
        out.append("RESULT %d %d %d %s" % (book["id"], relevance, book["score"], book["title"]))


def run_list(state, tokens, out):
    """Validate LIST and emit year-filtered books in deterministic order."""
    if len(tokens) != 1 and len(tokens) != 3:
        out.append("ERR ARGS")
        return
    low = 0
    high = 2100
    if len(tokens) == 3:
        low = parser.parse_int(tokens[1])
        high = parser.parse_int(tokens[2])
        if low is None or high is None:
            out.append("ERR INT")
            return
        if low < 0 or high > 2100 or low > high:
            out.append("ERR RANGE")
            return
    selected = query.year_range(state, low, high)
    if not selected:
        out.append("NONE")
        return
    for book in ranking.sort_list(selected):
        out.append("LIST %d %d %d %s" % (book["id"], book["year"], book["score"], book["title"]))


def dispatch(state, tokens, out):
    """Route one tokenized command to its handler."""
    cmd = tokens[0]
    if cmd == "ADD":
        mutations.add_book_command(state, tokens, out)
    elif cmd == "UPDATE":
        mutations.update_book_command(state, tokens, out)
    elif cmd == "DEL":
        mutations.delete_book_command(state, tokens, out)
    elif cmd == "SEARCH":
        run_search(state, tokens, out)
    elif cmd == "LIST":
        run_list(state, tokens, out)
    elif cmd == "READ":
        mutations.read_book_command(state, tokens, out)
    elif cmd == "DROP":
        mutations.drop_book_command(state, tokens, out)
    elif cmd == "UNDO":
        history.undo_command(state, tokens, out)
    elif cmd == "STATS":
        if len(tokens) != 1:
            out.append("ERR ARGS")
        else:
            out.append(analytics.format_stats(state))
    else:
        out.append("ERR CMD")


def main():
    """Read commands until EOF or QUIT, always exiting successfully."""
    state = new_store()
    for line in sys.stdin:
        clean = parser.trim(line)
        if not clean:
            continue
        tokens = parser.tokenize(clean)
        if tokens is None or not tokens:
            print("ERR ARGS")
            continue
        if tokens[0] == "QUIT":
            break
        out = []
        dispatch(state, tokens, out)
        for result in out:
            print(result)


if __name__ == "__main__":
    main()
