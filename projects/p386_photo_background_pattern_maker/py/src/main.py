"""Command router and stdin to stdout execution loop."""
import sys
import analytics
import history
import mutations
import parser
import ranking
import store


def dispatch(app, toks):
    """Route one tokenized line to its handler, returning output lines."""
    cmd = toks[0]
    if cmd == "INIT":
        return mutations.cmd_init(app, toks)
    if cmd == "LAYER":
        return mutations.cmd_layer(app, toks)
    if cmd == "ELEM":
        return mutations.cmd_elem(app, toks)
    if cmd == "MOVE":
        return mutations.cmd_move(app, toks)
    if cmd == "DEL":
        return mutations.cmd_del(app, toks)
    if cmd == "RANK":
        return ranking.handle_rank(app, toks)
    if cmd == "REPORT":
        return analytics.handle_report(app, toks)
    if cmd == "UNDO":
        return history.handle_undo(app, toks)
    return ["ERR SYNTAX"]


def run(stream):
    """Consume protocol lines until QUIT or EOF, printing each response."""
    app = store.new_app()
    for line in stream:
        toks = parser.tokenize(line)
        if not toks:
            continue
        if toks[0] == "QUIT":
            break
        for out in dispatch(app, toks):
            print(out)


def main():
    run(sys.stdin)


if __name__ == "__main__":
    main()
