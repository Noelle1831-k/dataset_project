"""Indexed in-memory repository for one dice-tower session."""


class Registry:
    """Hold configuration, active seed, rolls and aggregate player scores."""

    def __init__(self):
        self.config = None
        self.seed = 0
        self.rolls = []
        self.scores = []

    def reset(self, config):
        """Replace all session state with a fresh configuration."""
        self.config = dict(config)
        self.seed = config["seed"]
        self.rolls = []
        self.scores = [0 for _ in range(config["players"])]

    def is_ready(self):
        """Report whether INIT has created a usable session."""
        return self.config is not None

    def add_roll(self, record):
        """Append a roll, advance its seed and credit the acting player."""
        self.rolls.append(record)
        self.seed = record["seed_after"]
        self.scores[record["player"] - 1] += record["total"]

    def undo_roll(self):
        """Pop the newest roll and restore its pre-roll seed and score."""
        record = self.rolls.pop()
        self.seed = record["seed_before"]
        self.scores[record["player"] - 1] -= record["total"]
        return record

    def count(self):
        """Return the number of committed rolls."""
        return len(self.rolls)

    def next_player(self):
        """Return the player who will act on the next ROLL."""
        players = self.config["players"]
        return (len(self.rolls)) % players + 1

    def next_round(self):
        """Return the round number that the next ROLL belongs to."""
        players = self.config["players"]
        return len(self.rolls) // players + 1

    def score_text(self):
        """Render the score vector as comma-separated canonical integers."""
        return ",".join(str(value) for value in self.scores)
