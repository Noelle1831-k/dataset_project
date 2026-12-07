"""Stateful guild commands, policy thresholds and journal integration."""
from domain import (
    ARMORS,
    CRAFT_UNIT_COST,
    RANK_MAX,
    TACTICS,
    WEAPONS,
    create_hunter,
    hunt_rewards,
    tier_name,
)
from lexer import LexError, literal, parse_id, parse_int, require_keys


class OperationEngine:
    """Applies valid commands atomically after strict argument decoding."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, args):
        require_keys(args, ("id", "weapon", "armor", "rank"))
        hunter_id = parse_id(args["id"])
        weapon = literal(args["weapon"], WEAPONS)
        armor = literal(args["armor"], ARMORS)
        rank = parse_int(args["rank"], 0, RANK_MAX)
        if self.repository.has_hunter(hunter_id):
            raise LexError("DUP_ID")
        hunter = create_hunter(hunter_id, weapon, armor, rank)
        self.repository.add_hunter(hunter)
        return [
            f"REGISTER {hunter_id} OK weapon={weapon} armor={armor} "
            f"rank={rank} score=0 coins={hunter['coins']}"
        ]

    def hunt(self, args):
        require_keys(args, ("id", "monster", "tactic"))
        hunter_id = parse_id(args["id"])
        monster_id = parse_id(args["monster"])
        tactic = literal(args["tactic"], TACTICS)
        hunter = self.repository.get_hunter(hunter_id)
        if hunter is None:
            raise LexError("NO_HUNTER")
        monster = self.repository.get_monster(monster_id)
        if monster is None:
            raise LexError("NO_MONSTER")
        won, score_gain, coin_gain = hunt_rewards(hunter, monster, tactic)
        attack = 25 + WEAPONS[hunter["weapon"]] * 14
        attack += ARMORS[hunter["armor"]] * 7 + hunter["rank"] * 10
        attack += TACTICS[tactic]
        self.journal.record(hunter, "HUNT", score_gain)
        hunter["score"] += score_gain
        hunter["coins"] += coin_gain
        hunter["hunts"] += 1
        if hunter["hunts"] % 3 == 0:
            hunter["rank"] = min(RANK_MAX, hunter["rank"] + 1)
        outcome = "WIN" if won else "LOSS"
        return [
            f"HUNT {hunter_id} {outcome} monster={monster_id} attack={attack} "
            f"threat={monster['threat']} gain={score_gain} "
            f"score={hunter['score']} coins={hunter['coins']} "
            f"hunts={hunter['hunts']} rank={hunter['rank']}"
        ]

    def craft(self, args):
        require_keys(args, ("id", "slot", "tier"))
        hunter_id = parse_id(args["id"])
        slot = literal(args["slot"], ("weapon", "armor"))
        tier = parse_int(args["tier"], 1, 5)
        hunter = self.repository.get_hunter(hunter_id)
        if hunter is None:
            raise LexError("NO_HUNTER")
        current = WEAPONS[hunter["weapon"]] if slot == "weapon" else ARMORS[hunter["armor"]]
        if tier <= current:
            raise LexError("TIER")
        cost = (tier - current) * CRAFT_UNIT_COST
        if hunter["coins"] < cost:
            raise LexError("COINS")
        self.journal.record(hunter, "CRAFT")
        hunter["coins"] -= cost
        if slot == "weapon":
            hunter["weapon"] = tier_name(WEAPONS, tier)
        else:
            hunter["armor"] = tier_name(ARMORS, tier)
        return [
            f"CRAFT {hunter_id} OK slot={slot} tier={tier} cost={cost} "
            f"coins={hunter['coins']}"
        ]

    def rollback(self, args):
        require_keys(args, ("id", "steps"))
        hunter_id = parse_id(args["id"])
        steps = parse_int(args["steps"], 1, 1000)
        hunter = self.repository.get_hunter(hunter_id)
        if hunter is None:
            raise LexError("NO_HUNTER")
        actual, removed = self.journal.rollback(hunter, steps)
        return [
            f"ROLLBACK {hunter_id} OK steps={actual} removed={removed} "
            f"weapon={hunter['weapon']} armor={hunter['armor']} "
            f"rank={hunter['rank']} hunts={hunter['hunts']} "
            f"score={hunter['score']} coins={hunter['coins']}"
        ]
