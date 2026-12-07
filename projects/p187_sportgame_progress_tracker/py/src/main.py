"""Command router and stdin -> stdout execution loop."""

import sys

import parser
import store
import mutations
import history
import ranking
import analytics

COMMANDS = ("INIT", "ADD", "UPD", "DEL", "UNDO", "RANK", "STATS")


def dispatch(tracker, tokens):
    """Map one token list onto its handler, raising CommandError on misuse."""
    name = tokens[0]
    if name == "INIT":
        parser.expect_arity(tokens, 1)
        return [mutations.reset_all(tracker)]
    if name == "ADD":
        parser.expect_arity(tokens, 7)
        return [mutations.add_entry(tracker, tokens)]
    if name == "UPD":
        parser.expect_arity(tokens, 5)
        return [mutations.update_entry(tracker, tokens)]
    if name == "DEL":
        parser.expect_arity(tokens, 2)
        return [mutations.delete_entry(tracker, tokens)]
    if name == "UNDO":
        parser.expect_arity(tokens, 1)
        return [history.undo_last(tracker)]
    if name == "RANK":
        if len(tokens) != 3 and len(tokens) != 4:
            raise parser.CommandError("ERR SYNTAX")
        return ranking.rank_command(tracker, tokens)
    if name == "STATS":
        parser.expect_arity(tokens, 2)
        return [analytics.stats_command(tracker, tokens)]
    raise parser.CommandError("ERR UNKNOWN")


def run_stream(instream, outstream):
    """Read lines until EOF or QUIT, printing exactly one result per command."""
    tracker = store.new_tracker()
    for raw in instream:
        line = raw.strip()
        if len(line) == 0:
            continue
        tokens = parser.split_tokens(line)
        if tokens[0] == "QUIT":
            break
        try:
            for text in dispatch(tracker, tokens):
                outstream.write(text + "\n")
        except parser.CommandError as err:
            outstream.write(err.code + "\n")
        except (ValueError, IndexError):
            outstream.write("ERR ARG\n")


def main():
    run_stream(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    sys.exit(main())
