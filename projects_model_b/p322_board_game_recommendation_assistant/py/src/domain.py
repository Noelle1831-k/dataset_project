"""Immutable board-game entities, preference profiles and invariants."""
from dataclasses import dataclass
import lexer

PLAYER_MIN = 1
PLAYER_MAX = 12
MINUTE_MIN = 5
MINUTE_MAX = 600
COMPLEXITY_MIN = 1
COMPLEXITY_MAX = 5
RATING_MIN = 0
RATING_MAX = 100
TOP_MIN = 1
TOP_MAX = 50
GAME_KEYS = ("id", "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes")
PATCH_KEYS = ("name", "min_players", "max_players", "minutes", "complexity", "rating", "themes")


class DomainError(Exception):
    """A validated domain rule failed."""

    def __init__(self, code, field=None):
        super().__init__(code)
        self.code = code
        self.field = field


@dataclass(frozen=True)
class Game:
    id: str
    name: str
    min_players: int
    max_players: int
    minutes: int
    complexity: int
    rating: int
    themes: tuple


@dataclass(frozen=True)
class Preferences:
    players: int
    minutes: int
    complexity: int
    themes: tuple
    top: int


def _token(raw, limit, lower=False):
    if not 1 <= len(raw) <= limit or not raw.isascii():
        return None
    ok = all(("a" <= c <= "z") or ("A" <= c <= "Z") or ("0" <= c <= "9") or c in "_-" for c in raw)
    if not ok:
        return None
    return raw.lower() if lower else raw


def parse_themes(raw):
    pieces = raw.split(",")
    if not 1 <= len(pieces) <= 4:
        raise DomainError("BAD_ARG", "themes")
    clean = []
    for item in pieces:
        token = _token(item, 16, lower=True)
        if token is None or token in clean:
            raise DomainError("BAD_ARG", "themes")
        clean.append(token)
    return tuple(sorted(clean))


def validate_game(game):
    if _token(game.id, 24) is None:
        raise DomainError("BAD_ARG", "id")
    if _token(game.name, 40) is None:
        raise DomainError("BAD_ARG", "name")
    if not PLAYER_MIN <= game.min_players <= PLAYER_MAX:
        raise DomainError("BAD_ARG", "min_players")
    if not PLAYER_MIN <= game.max_players <= PLAYER_MAX:
        raise DomainError("BAD_ARG", "max_players")
    if game.min_players > game.max_players:
        raise DomainError("BAD_ARG", "players")
    if not MINUTE_MIN <= game.minutes <= MINUTE_MAX:
        raise DomainError("BAD_ARG", "minutes")
    if not COMPLEXITY_MIN <= game.complexity <= COMPLEXITY_MAX:
        raise DomainError("BAD_ARG", "complexity")
    if not RATING_MIN <= game.rating <= RATING_MAX:
        raise DomainError("BAD_ARG", "rating")
    if not 1 <= len(game.themes) <= 4:
        raise DomainError("BAD_ARG", "themes")
    return game


def build_game(args):
    lexer.ensure_allowed(args, GAME_KEYS)
    lexer.ensure_required(args, GAME_KEYS)
    game = Game(
        id=args["id"], name=args["name"],
        min_players=lexer.decode_int(args, "min_players"),
        max_players=lexer.decode_int(args, "max_players"),
        minutes=lexer.decode_int(args, "minutes"),
        complexity=lexer.decode_int(args, "complexity"),
        rating=lexer.decode_int(args, "rating"),
        themes=parse_themes(args["themes"]),
    )
    return validate_game(game)


def apply_patch(game, args):
    patch = {}
    for key in PATCH_KEYS:
        if key in args:
            if key == "name":
                patch[key] = _token(args[key], 40) or ""
            elif key == "themes":
                patch[key] = parse_themes(args[key])
            else:
                patch[key] = lexer.decode_int(args, key, required=True)
    if not patch:
        raise lexer.LexError("MISSING", "field")
    values = {name: getattr(game, name) for name in GAME_KEYS}
    values.update(patch)
    return validate_game(Game(**values))


def build_preferences(args):
    allowed = ("players", "minutes", "complexity", "themes", "top")
    lexer.ensure_allowed(args, allowed)
    lexer.ensure_required(args, ("players", "minutes", "complexity"))
    pref = Preferences(
        players=lexer.decode_int(args, "players"),
        minutes=lexer.decode_int(args, "minutes"),
        complexity=lexer.decode_int(args, "complexity"),
        themes=parse_themes(args["themes"]) if "themes" in args else (),
        top=lexer.decode_int(args, "top", default=5),
    )
    limits = (("players", PLAYER_MIN, PLAYER_MAX), ("minutes", MINUTE_MIN, MINUTE_MAX),
              ("complexity", COMPLEXITY_MIN, COMPLEXITY_MAX), ("top", TOP_MIN, TOP_MAX))
    for field, low, high in limits:
        if not low <= getattr(pref, field) <= high:
            raise DomainError("BAD_ARG", field)
    return pref
