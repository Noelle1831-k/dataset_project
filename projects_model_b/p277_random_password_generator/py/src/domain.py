"""Password recipe entities, character classes and policy invariants."""

from dataclasses import dataclass
import lexer

UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
LOWER = "abcdefghijklmnopqrstuvwxyz"
DIGITS = "0123456789"
SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/"
AMBIGUOUS = set("O0oIl1|2Z5S8B")
FLAG_KEYS = ("upper", "lower", "digits", "symbols")


@dataclass
class Recipe:
    """Mutable descriptor for one deterministic password policy."""
    rid: str
    length: int
    upper: int
    lower: int
    digits: int
    symbols: int
    ambiguous: int
    seed: int
    version: int = 1
    generated: bool = False
    password: str = ""
    score: int = 0
    entropy: int = 0


def class_count(recipe):
    """Number of enabled character classes."""
    return recipe.upper + recipe.lower + recipe.digits + recipe.symbols


def enabled_pools(recipe):
    """Return (name, alphabet) pairs in canonical order."""
    pools = []
    if recipe.upper:
        pools.append(("upper", UPPER))
    if recipe.lower:
        pools.append(("lower", LOWER))
    if recipe.digits:
        pools.append(("digits", DIGITS))
    if recipe.symbols:
        pools.append(("symbols", SYMBOLS))
    return pools


def clean_alphabet(text, ambiguous):
    """Remove visually ambiguous characters when requested."""
    if not ambiguous:
        return text
    return "".join(ch for ch in text if ch not in AMBIGUOUS)


def pool_size(recipe):
    """Total selectable alphabet size for the recipe."""
    total = 0
    for _, text in enabled_pools(recipe):
        total += len(clean_alphabet(text, recipe.ambiguous))
    return total


def ilog2(value):
    """Exact floor(log2(value)) using integer division."""
    bits = 0
    while value > 1:
        value //= 2
        bits += 1
    return bits


def validate_policy(length, upper, lower, digits, symbols):
    """Enforce length and at least-one-class invariants."""
    classes = upper + lower + digits + symbols
    if classes == 0:
        raise lexer.LexError("E_ARG", "at least one class must be enabled")
    if length < classes:
        raise lexer.LexError("E_RANGE", "length cannot cover enabled classes")


def build_recipe(values):
    """Construct and validate a recipe from a CREATE argument map."""
    rid = lexer.parse_id(values, "id", required=True)
    length = lexer.parse_int(values, "len", 4, 128, required=True)
    upper = lexer.parse_bool(values, "upper")
    lower = lexer.parse_bool(values, "lower")
    digits = lexer.parse_bool(values, "digits")
    symbols = lexer.parse_bool(values, "symbols")
    ambiguous = lexer.parse_bool(values, "ambiguous")
    seed = lexer.parse_int(values, "seed", 1, 2147483647, required=True)
    validate_policy(length, upper, lower, digits, symbols)
    return Recipe(rid, length, upper, lower, digits, symbols,
                  ambiguous, seed)


def clone_recipe(recipe):
    """Return an independent copy suitable for a journal checkpoint."""
    return Recipe(recipe.rid, recipe.length, recipe.upper, recipe.lower,
                  recipe.digits, recipe.symbols, recipe.ambiguous,
                  recipe.seed, recipe.version, recipe.generated,
                  recipe.password, recipe.score, recipe.entropy)


def signed_score(recipe):
    """Integer strength score; entropy bits plus class and symbol bonuses."""
    if not recipe.generated:
        return 0
    entropy = recipe.length * max(1, ilog2(pool_size(recipe)))
    return entropy + 100 * class_count(recipe) + (25 if recipe.symbols else 0) + (10 if recipe.digits else 0)


def invalidate(recipe):
    """Clear generated material after a policy edit."""
    recipe.generated = False
    recipe.password = ""
    recipe.score = 0
    recipe.entropy = 0
    recipe.version += 1
