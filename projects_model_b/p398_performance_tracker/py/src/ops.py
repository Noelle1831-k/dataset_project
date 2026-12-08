"""Stateful command policies for athlete lifecycle and scoring."""

from domain import build_player
from journal import JournalLog
from lexer import LexError, bounded_int, check_keys, decode_word, metric_name
from registry import Registry


class OperationEngine:
    """Apply validated mutations to the registry and journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _player(self, name):
        player = self.registry.require(name)
        if player is None:
            raise LexError("NOT_FOUND")
        return player

    def handle_register(self, args):
        """Create a unique athlete with zeroed metrics."""
        check_keys(args, {"name", "sport"}, ("name", "sport"))
        name = decode_word(args["name"])
        sport = decode_word(args["sport"])
        if self.registry.get(name) is not None:
            raise LexError("EXISTS")
        self.registry.add(build_player(name, sport))
        return f"OK REGISTER name={name} sport={sport}"

    def handle_update(self, args):
        """Set a score and retain the prior metric snapshot."""
        check_keys(args, {"player", "metric", "value"}, ("player", "metric", "value"))
        name = decode_word(args["player"])
        metric = metric_name(args)
        value = bounded_int(args, "value", 0, 100)
        player = self._player(name)
        before = player.snapshot()
        player.metrics[metric] = value
        self.registry.note_update()
        self.journal.record(name, before, player.snapshot())
        return f"OK UPDATE player={name} metric={metric} value={value} total={player.total()}"

    def handle_remove(self, args):
        """Delete an athlete and discard their rollback trail."""
        check_keys(args, {"player"}, ("player",))
        name = decode_word(args["player"])
        self._player(name)
        self.registry.remove(name)
        self.journal.clear(name)
        return f"OK REMOVE player={name}"

    def handle_rollback(self, args):
        """Replay a requested number of accepted updates."""
        check_keys(args, {"player", "steps"}, ("player", "steps"))
        name = decode_word(args["player"])
        steps = bounded_int(args, "steps", 1, 100)
        player = self._player(name)
        actual = self.journal.rollback(player, steps)
        return f"OK ROLLBACK player={name} steps={actual} total={player.total()}"
