"""Domain entities and deterministic scoring invariants."""

from dataclasses import dataclass

AGGRO = "AGGRO"
BALANCED = "BALANCED"
DEFENSIVE = "DEFENSIVE"
STRATEGY_ORDER = (AGGRO, BALANCED, DEFENSIVE)


@dataclass
class Player:
    """A registered player profile with rolling match aggregates."""

    player_id: str
    game_code: str
    skill_bp: int
    strategy: str
    matches: int = 0
    total: int = 0
    best: int = 0
    last: int = 0

    def average(self):
        """Return the non-negative integer historical average."""
        return self.total // self.matches if self.matches else 0

    def rating(self):
        """Return a skill-only seed score on the zero-to-thousand scale."""
        return self.skill_bp // 10


def valid_profile_fields(player_id, game_code, skill_bp, strategy):
    """Cross-check typed fields after lexical validation."""
    return bool(player_id) and bool(game_code) and 0 <= skill_bp <= 10000 and strategy in STRATEGY_ORDER


def build_player(player_id, game_code, skill_bp, strategy):
    """Construct a normalized profile without mutating registry state."""
    return Player(player_id, game_code, skill_bp, strategy, 0, 0, 0, 0)


def apply_score(player, score, table_size):
    """Apply one observed match, maintaining total, best, and last."""
    if score < 0 or score > 1000 or table_size < 2 or table_size > 8:
        return False
    player.matches += 1
    player.total += score
    player.last = score
    if player.matches == 1 or score > player.best:
        player.best = score
    return True


def projection(player, table_size):
    """Compute the integer score forecast for a requested table size."""
    skill_part = player.skill_bp // 10
    history = player.total // player.matches if player.matches else skill_part
    blend = (3 * skill_part + 2 * history) // 5
    if player.strategy == AGGRO:
        shift = 10 + (table_size - 2) * 7
    elif player.strategy == BALANCED:
        shift = (table_size - 1) * 2
    else:
        shift = -((table_size - 2) * 5)
    value = blend + shift
    if value < 0:
        return 0
    if value > 1000:
        return 1000
    return value
