"""Stateful catalog operations and mutation policy."""
import domain
import lexer
from domain import DomainError
from journal import JournalLog
from registry import GameRegistry


class OperationEngine:
    """Coordinates repository mutations, preferences and journaling."""

    def __init__(self):
        self.registry = GameRegistry()
        self.journal = JournalLog()
        self.pref = None

    def _capture(self):
        self.journal.capture(self.registry.all_games(), self.pref)

    def register(self, args):
        game = domain.build_game(args)
        if self.registry.contains(game.id):
            raise DomainError("EXISTS", game.id)
        self._capture()
        self.registry.add(game)
        return game

    def update(self, args):
        lexer.ensure_allowed(args, domain.PATCH_KEYS + ("id",))
        lexer.ensure_required(args, ("id",))
        if not any(key in args for key in domain.PATCH_KEYS):
            raise lexer.LexError("MISSING", "field")
        old = self.registry.get(args["id"])
        fresh = domain.apply_patch(old, args)
        changed = sum(1 for key in domain.PATCH_KEYS if key in args)
        self._capture()
        self.registry.replace(fresh)
        return fresh, changed

    def remove(self, args):
        lexer.ensure_allowed(args, ("id",))
        lexer.ensure_required(args, ("id",))
        old = self.registry.get(args["id"])
        self._capture()
        self.registry.remove(old.id)
        return old

    def set_preferences(self, args):
        pref = domain.build_preferences(args)
        self._capture()
        self.pref = pref
        return pref

    def recommend_top(self, args):
        lexer.ensure_allowed(args, ("top",))
        if self.pref is None:
            raise DomainError("NO_PROFILE")
        top = lexer.decode_int(args, "top", default=self.pref.top)
        if not domain.TOP_MIN <= top <= domain.TOP_MAX:
            raise DomainError("BAD_ARG", "top")
        return top

    def rollback(self, args):
        lexer.ensure_allowed(args, ("steps",))
        lexer.ensure_required(args, ("steps",))
        steps = lexer.decode_int(args, "steps")
        target, remaining = self.journal.rollback(steps, self.registry)
        self.pref = target.pref
        return steps, remaining, target

    def statistics(self):
        from metrics import collect_stats
        return collect_stats(self.registry.all_games())
