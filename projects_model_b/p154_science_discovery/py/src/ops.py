"""Stateful experiment operations and policy enforcement."""
from domain import (
    RUN_CAP,
    SAMPLE_CAP,
    STATUS_ACTIVE,
    STATUS_REMOVED,
    STATUS_VERIFIED,
    apply_run,
    create_experiment,
    status_name,
)


class OperationEngine:
    """Applies commands to a registry while journaling every mutation."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, ident, field, tier):
        if self.registry.get(ident) is not None:
            return "DUP", None
        experiment = create_experiment(ident, field, tier)
        if not self.registry.add(experiment):
            return "LIMIT", None
        return None, "OK REGISTER %s" % ident

    def run(self, ident, samples):
        experiment = self.registry.get(ident)
        if experiment is None:
            return "NOTFOUND", None
        if experiment.status in (STATUS_REMOVED, STATUS_VERIFIED):
            return "STATE", None
        if experiment.runs >= RUN_CAP or experiment.samples + samples > SAMPLE_CAP:
            return "LIMIT", None
        if not self.journal.record(experiment):
            return "LIMIT", None
        gain = apply_run(experiment, samples)
        state = status_name(experiment.status)
        return None, "OK RUN %s gain=%d score=%d status=%s" % (
            ident, gain, experiment.score, state)

    def update(self, ident, tier):
        experiment = self.registry.get(ident)
        if experiment is None:
            return "NOTFOUND", None
        if experiment.status in (STATUS_REMOVED, STATUS_VERIFIED):
            return "STATE", None
        if experiment.tier == tier:
            return "NOOP", None
        if not self.journal.record(experiment):
            return "LIMIT", None
        experiment.tier = tier
        experiment.revision += 1
        return None, "OK UPDATE %s tier=%d rev=%d" % (ident, tier, experiment.revision)

    def remove(self, ident):
        experiment = self.registry.get(ident)
        if experiment is None:
            return "NOTFOUND", None
        if experiment.status == STATUS_REMOVED:
            return "STATE", None
        if not self.journal.record(experiment):
            return "LIMIT", None
        experiment.status = STATUS_REMOVED
        experiment.revision += 1
        return None, "OK REMOVE %s rev=%d" % (ident, experiment.revision)

    def rollback(self, ident):
        if self.registry.get(ident) is None:
            return "NOTFOUND", None
        restored = self.journal.restore(ident)
        if restored is None:
            return "EMPTY", None
        self.registry.put(restored)
        state = status_name(restored.status)
        return None, "OK ROLLBACK %s rev=%d status=%s" % (
            ident, restored.revision, state)
