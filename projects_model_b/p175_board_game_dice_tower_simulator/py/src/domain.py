"""Dice-tower domain entities, limits and deterministic die generation."""

DEFAULTS = {"seed": 1, "players": 2, "dice": 2, "sides": 6}
LIMITS = {
    "seed": (0, 2147483647),
    "players": (1, 8),
    "dice": (1, 6),
    "sides": (2, 20),
}
LCG_MULT = 1103515245
LCG_ADD = 12345
LCG_MASK = 0x7FFFFFFF


def build_config(values):
    """Merge defaults with validated arguments and return a config dict."""
    config = dict(DEFAULTS)
    config.update(values)
    for key, (low, high) in LIMITS.items():
        if not low <= config[key] <= high:
            return None
    return config


def advance_seed(seed):
    """Advance the 31-bit linear congruential generator exactly once."""
    return (seed * LCG_MULT + LCG_ADD) & LCG_MASK


def roll_values(seed, count, sides):
    """Return generated dice and the post-roll seed."""
    values = []
    current = seed
    for _ in range(count):
        current = advance_seed(current)
        values.append(current % sides + 1)
    return values, current


def make_roll(seq, player, rounds, values, seed_after):
    """Build an immutable roll record with its score and seed checkpoint."""
    player_count = len(rounds)
    return {
        "seq": seq,
        "player": player,
        "round": (seq - 1) // player_count + 1,
        "dice": list(values),
        "total": sum(values),
        "seed_after": seed_after,
    }


def player_id(turn, players):
    """Map a one-based turn counter to a one-based player id."""
    return (turn - 1) % players + 1
