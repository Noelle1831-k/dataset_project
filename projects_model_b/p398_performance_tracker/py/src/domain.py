"""Athlete entities, metric invariants and performance bands."""

from dataclasses import dataclass, field

METRICS = ("speed", "agility", "accuracy")
BANDS = ("developing", "steady", "elite")
SCORE_MIN = 0
SCORE_MAX = 100


@dataclass
class Player:
    """One registered athlete and three integer performance scores."""

    name: str
    sport: str
    metrics: dict = field(default_factory=lambda: {key: 0 for key in METRICS})

    def total(self):
        """Sum all metric scores."""
        return sum(self.metrics[key] for key in METRICS)

    def snapshot(self):
        """Return a detached metric snapshot."""
        return {key: self.metrics[key] for key in METRICS}

    def restore(self, snap):
        """Restore metrics from a previously captured snapshot."""
        self.metrics = {key: snap[key] for key in METRICS}

    def best_metric(self):
        """Choose the highest score, breaking ties by metric name."""
        return sorted(METRICS, key=lambda key: (-self.metrics[key], key))[0]


def build_player(name, sport):
    """Construct a validated zeroed athlete."""
    return Player(name=name, sport=sport)


def validate_score(value):
    """Return a valid score or raise a protocol-friendly value error."""
    if not isinstance(value, int) or value < SCORE_MIN or value > SCORE_MAX:
        raise ValueError("score")
    return value


def performance_band(total):
    """Map a three-metric total to a stable coaching band."""
    if total >= 240:
        return BANDS[2]
    if total >= 180:
        return BANDS[1]
    return BANDS[0]


def metric_values(player):
    """Return metric values in protocol order."""
    return [player.metrics[key] for key in METRICS]
