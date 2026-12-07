"""Table router and stdin-to-stdout loop for Tile Placer."""

import sys

from domain import MAX_PLAYERS, MAX_SIDE, MAX_TARGET, MIN_SIDE
from journal import JournalLog
from lexer import (
    LexError,
    allow_only,
    decode_int,
    in_range,
    parse_line,
    require_keys,
)
import metrics
from ops import OperationEngine
from registry import Registry
import search


class TilePlacerApp:
    """Dispatch protocol commands over one resident game table."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.ops = OperationEngine(self.registry, self.journal)
        self.routes = {
            "INIT": self.handle_init,
            "PLACE": self.handle_place,
            "REMOVE": self.handle_remove,
            "ROLLBACK": self.handle_rollback,
            "LEADERBOARD": self.handle_leaderboard,
            "INSPECT": self.handle_inspect,
        }

    def handle_init(self, fields):
        """Recreate the table and erase prior journal history."""
        allow_only(fields, {"rows", "cols", "players", "target"})
        require_keys(fields, ("rows", "cols"))
        rows = decode_int(fields, "rows")
        cols = decode_int(fields, "cols")
        players = decode_int(fields, "players", 2)
        target = decode_int(fields, "target", 0)
        in_range(rows, MIN_SIDE, MAX_SIDE)
        in_range(cols, MIN_SIDE, MAX_SIDE)
        in_range(players, 1, MAX_PLAYERS)
        in_range(target, 0, MAX_TARGET)
        self.registry.initialize(rows, cols, players, target)
        self.journal.clear()
        return [
            f"OK INIT rows={rows} cols={cols} players={players} target={target}"
        ]

    def handle_place(self, fields):
        """Execute one turn placement and render its incremental score."""
        result = self.ops.place(fields)
        placement = result["placement"]
        return [
            f"OK PLACE player={placement.player} tile={placement.tile} "
            f"row={placement.row} col={placement.col} points={placement.points} "
            f"score={result['score']} turn={result['turn']} filled={result['filled']}"
        ]

    def handle_remove(self, fields):
        """Execute a non-turn-consuming cell removal."""
        result = self.ops.remove(fields)
        placement = result["placement"]
        return [
            f"OK REMOVE tile={placement.tile} row={placement.row} col={placement.col} "
            f"points={placement.points} player={placement.player} "
            f"score={result['score']} filled={result['filled']}"
        ]

    def handle_rollback(self, fields):
        """Rewind the requested number of retained journal entries."""
        result = self.ops.rollback(fields)
        return [
            f"OK ROLLBACK steps={result['steps']} entries={result['entries']}"
        ]

    def handle_leaderboard(self, fields):
        """Print ranked player totals using stable multi-key sorting."""
        self.registry.ensure_ready()
        allow_only(fields, set())
        return search.leaderboard_lines(self.registry)

    def handle_inspect(self, fields):
        """Select board, player or cell view from mutually exclusive keys."""
        self.registry.ensure_ready()
        allow_only(fields, {"player", "row", "col"})
        if "player" in fields:
            if "row" in fields or "col" in fields:
                raise LexError("ARG")
            pid = decode_int(fields, "player")
            in_range(pid, 1, self.registry.player_count)
            calculator = metrics.MetricsCalculator(self.registry)
            return [metrics.format_player(self.registry, calculator, pid)]
        if "row" in fields or "col" in fields:
            require_keys(fields, ("row", "col"))
            row = decode_int(fields, "row")
            col = decode_int(fields, "col")
            in_range(row, 0, self.registry.rows - 1)
            in_range(col, 0, self.registry.cols - 1)
            return [search.render_cell(self.registry.cell(row, col)) or
                    f"CELL row={row} col={col} tile=NONE player=0 points=0"]
        calculator = metrics.MetricsCalculator(self.registry)
        lines = [metrics.format_board_header(self.registry), calculator.render_metrics()]
        for placement in search.occupied_cells(self.registry):
            lines.append(search.render_cell(placement))
        return lines


def run():
    """Read protocol lines until EXIT, QUIT, or EOF."""
    app = TilePlacerApp()
    while True:
        line = sys.stdin.readline()
        if line == "":
            break
        if not line.strip():
            continue
        try:
            parsed = parse_line(line)
            if parsed is None:
                continue
            command, fields = parsed
            if command in ("EXIT", "QUIT"):
                break
            handler = app.routes.get(command)
            if handler is None:
                print("ERR CMD")
                continue
            for output in handler(fields):
                print(output)
        except LexError as error:
            print(f"ERR {error.code}")
        except ValueError as error:
            print(f"ERR {error}")
    return 0


if __name__ == "__main__":
    sys.exit(run())
