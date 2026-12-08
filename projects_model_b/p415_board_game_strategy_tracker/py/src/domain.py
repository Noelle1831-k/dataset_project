"""Strategy entities, move policy, and grade thresholds."""
from dataclasses import dataclass

ARCHETYPES = ("RUSH", "CONTROL", "ECON", "HYBRID")
ACTIONS = ("CLAIM", "BUILD", "STRIKE", "ADAPT")
BONUS = {"RUSH": ("STRIKE", 5), "CONTROL": ("ADAPT", 3),
         "ECON": ("BUILD", 4), "HYBRID": (None, 2)}


@dataclass
class Strategy:
    ident: str
    archetype: str
    risk: int
    focus: int
    score: int = 0
    moves: int = 0

    def snapshot(self):
        return (self.score, self.risk, self.focus, self.moves)

    def restore(self, snap):
        self.score, self.risk, self.focus, self.moves = snap


def create_strategy(ident, archetype, risk, focus):
    return Strategy(ident, archetype, risk, focus)


def apply_move(strategy, action, tile, value):
    score = value
    if action == "CLAIM":
        score += tile // 8
        drisk, dfocus = -1, 1
    elif action == "BUILD":
        score += 2 * value + 5
        drisk, dfocus = -2, 2
    elif action == "STRIKE":
        score += 3 * value + tile % 6 + 5
        drisk, dfocus = 3, -1
    else:
        score += strategy.focus // 4 + strategy.risk // 5 + 4
        drisk, dfocus = -1, 1
    bonus_action, bonus = BONUS[strategy.archetype]
    if bonus_action is None or bonus_action == action:
        score += bonus
    strategy.score += score
    strategy.risk = min(100, max(0, strategy.risk + drisk))
    strategy.focus = min(100, max(0, strategy.focus + dfocus))
    strategy.moves += 1


def grade(score):
    if score >= 120:
        return "S"
    if score >= 80:
        return "A"
    if score >= 40:
        return "B"
    if score >= 10:
        return "C"
    return "D"
