"""Experiment entities, field weights, and lifecycle invariants."""
from dataclasses import dataclass

FIELD_WEIGHTS = {
    "physics": 5,
    "chemistry": 4,
    "biology": 3,
    "astronomy": 6,
    "geology": 2,
}
STATUS_OPEN = 0
STATUS_ACTIVE = 1
STATUS_VERIFIED = 2
STATUS_REMOVED = 3
STATUS_LABELS = ("OPEN", "ACTIVE", "VERIFIED", "REMOVED")
VERIFY_SCORE = 2000
SAMPLE_CAP = 3000
RUN_CAP = 20


@dataclass
class Experiment:
    ident: str
    field: str
    tier: int
    status: int = STATUS_OPEN
    score: int = 0
    samples: int = 0
    runs: int = 0
    revision: int = 1
    active: int = 1


def valid_field(field):
    return field in FIELD_WEIGHTS


def field_weight(field):
    return FIELD_WEIGHTS.get(field, 0)


def create_experiment(ident, field, tier):
    return Experiment(ident=ident, field=field, tier=tier)


def status_name(status):
    if 0 <= status < len(STATUS_LABELS):
        return STATUS_LABELS[status]
    return "UNKNOWN"


def status_for_score(score):
    if score >= VERIFY_SCORE:
        return STATUS_VERIFIED
    if score > 0:
        return STATUS_ACTIVE
    return STATUS_OPEN


def apply_run(experiment, amount):
    """Mutate an experiment with one valid discovery run."""
    gain = amount * (field_weight(experiment.field) + experiment.tier)
    experiment.score += gain
    experiment.samples += amount
    experiment.runs += 1
    experiment.status = status_for_score(experiment.score)
    experiment.revision += 1
    return gain
