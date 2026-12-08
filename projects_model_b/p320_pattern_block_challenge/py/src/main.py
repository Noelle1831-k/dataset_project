"""Pattern Block Challenge CLI router and stdin-to-stdout loop."""
import sys
from lexer import LexError, no_args, tokenize
from registry import Registry
from journal import Journal, undo
from ops import action_init, action_move, action_place, action_remove
from search import query
from metrics import render_report
from domain import first_empty

class EngineState:
    """Mutable state shared by the command services."""
    def __init__(self):
        self.initialized = False
        self.level = 0
        self.rows = 0
        self.cols = 0
        self.registry = Registry()
        self.journal = Journal()

def dispatch(state, command, args):
    """Route one parsed command to a service function."""
    if command == "INIT":
        return [action_init(state, args)]
    if command == "PLACE":
        return [action_place(state, args)]
    if command == "MOVE":
        return [action_move(state, args)]
    if command == "REMOVE":
        return [action_remove(state, args)]
    if command == "UNDO":
        if not state.initialized:
            raise LexError("NO_INIT")
        return [undo(state, args)]
    if command == "REPORT":
        if not state.initialized:
            raise LexError("NO_INIT")
        rows, hint, empty = query(state, args)
        return render_report(state, rows, hint, empty)
    if command in ("EXIT", "QUIT"):
        no_args(args)
        return []
    raise LexError("CMD")

def run(lines):
    """Process input lines, collecting output while isolating all errors."""
    state = EngineState()
    output = []
    for line in lines:
        if not line.strip():
            continue
        try:
            parsed = tokenize(line)
            if parsed is None:
                continue
            command, args = parsed
            if command in ("EXIT", "QUIT"):
                no_args(args)
                break
            output.extend(dispatch(state, command, args))
        except LexError as exc:
            output.append("ERR " + exc.code)
        except Exception:
            output.append("ERR ARG")
    return output

def main():
    """Read all stdin lines and print the deterministic transcript."""
    lines = sys.stdin.read().splitlines()
    result = run(lines)
    if result:
        print("\n".join(result))
    return 0

if __name__ == "__main__":
    sys.exit(main())
