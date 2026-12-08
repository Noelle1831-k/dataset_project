"""Stateful puzzle operations, turn policy, and command-level handlers."""
from domain import STATUS_ACTIVE, STATUS_LOST, STATUS_WON
from journal import JournalLog, build_entry, render_last
from lexer import CliError, decode_fields, decode_int, require_fields
from registry import Repository

INIT_KEYS = ("size", "colors", "moves", "target", "seed")
SWAP_KEYS = ("r1", "c1", "r2", "c2")


class OperationEngine:
    """Coordinate repository mutation with journal-backed undo."""

    __slots__ = ("repository", "journal")

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def initialize(self, tokens):
        """Reset all state from a fully specified INIT command."""
        fields = decode_fields(tokens[1:])
        raw = require_fields(fields, INIT_KEYS)
        size = decode_int(raw[0], 3, 9)
        colors = decode_int(raw[1], 2, 6)
        moves = decode_int(raw[2], 1, 99)
        target = decode_int(raw[3], 1, 999)
        seed = decode_int(raw[4], 0, 65535)
        self.repository.reset(size, colors, moves, target, seed)
        self.journal.clear()
        return (
            "OK INIT size={} colors={} moves={} target={} seed={}".format(
                size, colors, moves, target, seed
            )
        )

    def _require_game(self):
        """Raise when no board has been initialized."""
        if not self.repository.has_game():
            raise CliError("ERR NO_GAME")

    def swap(self, tokens):
        """Validate, resolve, score, and journal one adjacent swap."""
        self._require_game()
        if self.repository.status != STATUS_ACTIVE:
            raise CliError("ERR GAME_OVER")
        fields = decode_fields(tokens[1:])
        raw = require_fields(fields, SWAP_KEYS)
        r1, c1, r2, c2 = [decode_int(value, 0, 99) for value in raw]
        repo = self.repository
        if not (repo.in_bounds(r1, c1) and repo.in_bounds(r2, c2)):
            raise CliError("ERR BOUNDS")
        if not repo.adjacent(r1, c1, r2, c2):
            raise CliError("ERR ADJACENCY")

        snapshot = repo.snapshot()
        trial = repo.board.clone()
        trial.swap(r1, c1, r2, c2)
        if not trial.find_matches():
            raise CliError("ERR NO_MATCH")
        repo.adopt_board(trial)
        result = repo.board.resolve(True)
        repo.score += result["gain"]
        repo.cleared += result["cleared"]
        repo.max_combo = max(repo.max_combo, result["combo"])
        repo.moves_left -= 1
        if repo.cleared >= repo.target:
            repo.status = STATUS_WON
        elif repo.moves_left == 0:
            repo.status = STATUS_LOST
        else:
            repo.status = STATUS_ACTIVE

        turn = self.journal.count() + 1
        entry = build_entry(
            turn, r1, c1, r2, c2, result["gain"],
            result["combo"], repo.score,
        )
        entry["status"] = repo.status
        self.journal.push(snapshot, entry)
        return (
            "OK SWAP gain={} combo={} score={} cleared={} "
            "moves_left={} status={}".format(
                result["gain"], result["combo"], repo.score, repo.cleared,
                repo.moves_left, repo.status,
            )
        )

    def undo(self, tokens):
        """Roll back the newest successful transaction."""
        self._require_game()
        if len(tokens) > 1:
            raise CliError("ERR ARGS")
        if not self.journal.can_undo():
            raise CliError("ERR UNDO_EMPTY")
        state, _entry = self.journal.pop()
        self.repository.restore(state)
        repo = self.repository
        return (
            "OK UNDO moves_left={} score={} cleared={} status={} history={}".format(
                repo.moves_left, repo.score, repo.cleared, repo.status,
                self.journal.count(),
            )
        )

    def filter_color(self, tokens):
        """Return row-major coordinates occupied by one palette color."""
        self._require_game()
        fields = decode_fields(tokens[1:])
        color = decode_int(require_fields(fields, ("color",))[0], 0, 99)
        if color >= self.repository.board.colors:
            raise CliError("ERR COLOR")
        cells = self.repository.cells_for_color(color)
        body = ";".join("{},{}".format(row, col) for row, col in cells)
        if not body:
            body = "-"
        return "OK FILTER color={} count={} cells={}".format(color, len(cells), body)

    def history(self, tokens):
        """Render the retained transaction count and newest record."""
        self._require_game()
        if len(tokens) > 1:
            raise CliError("ERR ARGS")
        return "OK HISTORY count={} last={}".format(
            self.journal.count(), render_last(self.journal.last())
        )
