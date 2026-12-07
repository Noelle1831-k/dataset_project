"""Stateful profile and gameplay operations with validation-first policy rules."""

from lexer import LexError, allow_only, parse_uint, require
from domain import TARGET_PAIRS, make_player, score_game, validate_difficulty
from domain import validate_game, validate_name, validate_theme


class OperationEngine:
    """Applies mutating commands and records a snapshot before each commit."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, fields):
        """Create one unique profile and return its canonical confirmation."""
        allow_only(fields, ("name", "theme", "difficulty"))
        name = validate_name(require(fields, "name"))
        theme = validate_theme(require(fields, "theme"))
        difficulty = validate_difficulty(require(fields, "difficulty"))
        if self.repository.get(name) is not None:
            raise LexError("DUPLICATE")
        self.journal.record(self.repository, "REGISTER")
        self.repository.add(make_player(name, theme, difficulty))
        return f"OK REGISTER name={name} theme={theme} difficulty={difficulty}"

    def update(self, fields):
        """Edit either profile attribute, requiring at least one change field."""
        allow_only(fields, ("name", "theme", "difficulty"))
        name = validate_name(require(fields, "name"))
        if "theme" not in fields and "difficulty" not in fields:
            raise LexError("ARG")
        theme = validate_theme(fields["theme"]) if "theme" in fields else None
        difficulty = (validate_difficulty(fields["difficulty"])
                      if "difficulty" in fields else None)
        player = self.repository.get(name)
        if player is None:
            raise LexError("NOT_FOUND")
        self.journal.record(self.repository, "UPDATE")
        if theme is not None:
            player.theme = theme
        if difficulty is not None:
            player.difficulty = difficulty
        return (f"OK UPDATE name={name} theme={player.theme} "
                f"difficulty={player.difficulty}")

    def remove(self, fields):
        """Delete an existing profile after journaling the pre-change state."""
        allow_only(fields, ("name",))
        name = validate_name(require(fields, "name"))
        if self.repository.get(name) is None:
            raise LexError("NOT_FOUND")
        self.journal.record(self.repository, "REMOVE")
        self.repository.remove(name)
        return f"OK REMOVE name={name}"

    def play(self, fields):
        """Validate a game, compute its integer score, and update aggregates."""
        allow_only(fields, ("player", "moves", "matches", "time_ms"))
        name = validate_name(require(fields, "player"))
        moves = parse_uint(require(fields, "moves"))
        matches = parse_uint(require(fields, "matches"))
        time_ms = parse_uint(require(fields, "time_ms"))
        player = self.repository.get(name)
        if player is None:
            raise LexError("NOT_FOUND")
        validate_game(player, moves, matches, time_ms)
        score = score_game(moves, matches, time_ms, player.difficulty)
        self.journal.record(self.repository, "PLAY")
        player.games += 1
        player.total_moves += moves
        player.total_matches += matches
        player.total_time_ms += time_ms
        if matches == TARGET_PAIRS[player.difficulty]:
            player.completed_games += 1
        player.last_score = score
        new_best = 1 if score > player.best_score else 0
        if new_best:
            player.best_score = score
        return (f"OK PLAY name={name} score={score} best={player.best_score} "
                f"new_best={new_best}")
