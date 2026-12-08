"""Command table and stdin-to-stdout loop for the sanctuary engine."""

import sys

from domain import CARE_KINDS, HABITATS, SPECIES
from journal import JournalLog
from lexer import (LexError, decode_args, decode_choice, decode_id, decode_int,
                   require, tokenize)
from metrics import render_row, summarize
from ops import OperationEngine
from registry import Repository
from search import filter_residents, rank_residents, status_tokens

COMMAND_ARGS = {
    "RESCUE": {"id", "species", "habitat", "health"},
    "CARE": {"id", "kind", "units"},
    "RELEASE": {"id"},
    "ROLLBACK": {"steps"},
    "FILTER": {"species", "habitat", "status", "min_wellness"},
    "LEADERBOARD": {"top"},
    "STATS": set(),
}

STOP_WORDS = frozenset({"EXIT", "QUIT"})


def normalize(command, pairs):
    """Decode raw pairs into typed arguments for the selected command."""
    args = decode_args(pairs, COMMAND_ARGS[command])
    if command == "RESCUE":
        require(args, ("id", "species", "habitat", "health"))
        args["id"] = decode_id(args["id"])
        args["species"] = decode_choice(args["species"], SPECIES)
        args["habitat"] = decode_choice(args["habitat"], HABITATS)
        args["health"] = decode_int(args["health"], 0, 100)
    elif command == "CARE":
        require(args, ("id", "kind", "units"))
        args["id"] = decode_id(args["id"])
        args["kind"] = decode_choice(args["kind"], CARE_KINDS)
        args["units"] = decode_int(args["units"], 1, 9)
    elif command == "RELEASE":
        require(args, ("id",))
        args["id"] = decode_id(args["id"])
    elif command == "ROLLBACK":
        require(args, ("steps",))
        args["steps"] = decode_int(args["steps"], 1, 512)
    elif command == "FILTER":
        if "species" in args:
            args["species"] = decode_choice(args["species"], SPECIES)
        if "habitat" in args:
            args["habitat"] = decode_choice(args["habitat"], HABITATS)
        if "status" in args:
            args["status"] = decode_choice(args["status"], status_tokens())
        if "min_wellness" in args:
            args["min_wellness"] = decode_int(args["min_wellness"], 0, 100)
    elif command == "LEADERBOARD":
        require(args, ("top",))
        args["top"] = decode_int(args["top"], 1, 50)
    return args


def dispatch(session, command, args):
    """Route one decoded request to the engine and return output lines."""
    if command == "RESCUE":
        return [session.engine.rescue(args)]
    if command == "CARE":
        return [session.engine.care(args)]
    if command == "RELEASE":
        return [session.engine.release(args)]
    if command == "ROLLBACK":
        if not session.journal.replay(session.registry, args["steps"]):
            raise LexError("EMPTY")
        return ["OK ROLLBACK steps=%d depth=%d" % (args["steps"],
                                                   session.journal.depth())]
    if command == "FILTER":
        rows = filter_residents(session.registry, args)
        return ["OK FILTER count=%d" % len(rows)] + [render_row(row) for row in rows]
    if command == "LEADERBOARD":
        rows = rank_residents(session.registry, args["top"])
        return ["OK LEADERBOARD count=%d" % len(rows)] + [render_row(row) for row in rows]
    return [summarize(session.registry)]


class SanctuarySession:
    """Holds the registry, journal and engine for one CLI run."""

    def __init__(self):
        self.registry = Repository()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)

    def handle(self, line):
        """Translate one raw line into output lines and a stop flag."""
        command, pairs = tokenize(line)
        if command is None:
            return [], False
        if command in STOP_WORDS:
            return [], True
        if command not in COMMAND_ARGS:
            raise LexError("UNKNOWN")
        return dispatch(self, command, normalize(command, pairs)), False


def run(stream):
    """Consume the line stream, always emitting diagnostics without crashing."""
    session = SanctuarySession()
    output = []
    for raw in stream:
        try:
            lines, stop = session.handle(raw)
            output.extend(lines)
            if stop:
                break
        except LexError as error:
            output.append("ERR " + error.code)
    sys.stdout.write("".join(line + "\n" for line in output))


if __name__ == "__main__":
    run(sys.stdin)
