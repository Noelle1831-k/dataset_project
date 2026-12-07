"""Stateful command operations and policy validation for dice sessions."""

import domain


class OperationEngine:
    """Coordinate registry mutation and journal checkpoints."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal
        self.seq = 0

    def initialize(self, args):
        """Reset the session after validating merged INIT parameters."""
        config = domain.build_config(args)
        if config is None:
            return ["ERR RANGE"]
        self.registry.reset(config)
        self.journal.clear()
        self.seq = 0
        return [
            "OK INIT seed={} players={} dice={} sides={}".format(
                config["seed"],
                config["players"],
                config["dice"],
                config["sides"],
            )
        ]

    def roll(self):
        """Generate one deterministic turn and commit it."""
        if not self.registry.is_ready():
            return ["ERR STATE"]
        config = self.registry.config
        before = self.registry.seed
        values, after = domain.roll_values(before, config["dice"], config["sides"])
        self.seq += 1
        player = domain.player_id(self.seq, config["players"])
        record = domain.make_roll(self.seq, player, self.registry.scores, values, after)
        record["seed_before"] = before
        self.registry.add_roll(record)
        self.journal.record(record)
        dice_text = ",".join(str(value) for value in values)
        return [
            "OK ROLL seq={} player={} round={} dice={} total={}".format(
                record["seq"], record["player"], record["round"], dice_text, record["total"]
            )
        ]

    def undo(self):
        """Roll back the newest committed roll, retaining prior history."""
        record = self.journal.undo()
        if record is None:
            return ["ERR EMPTY"]
        actual = self.registry.undo_roll()
        self.seq -= 1
        return [
            "OK UNDO seq={} restored_seed={}".format(actual["seq"], self.registry.seed)
        ]

    def state(self):
        """Render the live session summary."""
        if not self.registry.is_ready():
            return ["ERR STATE"]
        config = self.registry.config
        return [
            "OK STATE seed={} players={} dice={} sides={} rolls={} player={} round={} scores={}".format(
                self.registry.seed,
                config["players"],
                config["dice"],
                config["sides"],
                self.registry.count(),
                self.registry.next_player(),
                self.registry.next_round(),
                self.registry.score_text(),
            )
        ]
