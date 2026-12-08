"""Stateful expedition operations, policy limits and transaction hooks."""
from domain import (Expedition, RunRecord, STATUS_DIVING, STATUS_SURFACED,
                    make_artifact, valid_site, profile_summary)
from lexer import int_field, parse_kv, reject_extra


class OperationEngine:
    def __init__(self, state, registry, journal):
        self.state = state
        self.registry = registry
        self.journal = journal

    def _ready(self):
        return None if self.state.initialized else ["ERR INIT"]

    def init(self, tokens):
        fields, bad = parse_kv(tokens)
        if fields is None:
            return [f"ERR ARG {bad}"]
        extra = reject_extra(fields, {"capacity", "oxygen"})
        if extra is not None:
            return [f"ERR ARG {extra}"]
        capacity = int_field(fields, "capacity", 60, 1, 500)
        oxygen = int_field(fields, "oxygen", 100, 1, 200)
        if capacity is None or oxygen is None:
            return ["ERR ARG capacity/oxygen"]
        old = self.state
        self.state = Expedition(capacity=capacity, oxygen=oxygen,
                                runs=list(old.runs), next_run=old.next_run,
                                initialized=True)
        self.registry.bind(self.state)
        self.journal.clear()
        return [f"OK INIT capacity={capacity} oxygen={oxygen} runs={len(old.runs)}"]

    def dive(self, tokens):
        guard = self._ready()
        if guard:
            return guard
        fields, bad = parse_kv(tokens)
        if fields is None or len(fields) != 1 or "site" not in fields:
            return [f"ERR ARG {bad if bad else 'site'}"]
        site = fields["site"]
        if not valid_site(site):
            return [f"ERR SITE {site}"]
        if self.state.status == STATUS_SURFACED:
            return ["ERR STATE surfaced"]
        depth, cost = profile_summary(site)
        if self.state.oxygen < cost:
            return [f"ERR OXYGEN needed={cost} available={self.state.oxygen}"]
        self.journal.record(self.state)
        self.state.turn += 1
        self.state.dives += 1
        self.state.site = site
        self.state.depth = depth
        self.state.oxygen -= cost
        self.state.status = STATUS_DIVING
        artifact = self.registry.add(make_artifact(self.state, site))
        if artifact.hazard and self.state.oxygen >= 10:
            self.state.oxygen -= 10
        elif artifact.hazard:
            self.state.oxygen = 0
        hazard = "current" if artifact.hazard else "none"
        return [f"OK DIVE turn={self.state.turn} site={site} depth={depth} oxygen={self.state.oxygen}",
                f"FIND id={artifact.ident} type={artifact.kind} weight={artifact.weight} value={artifact.value} hazard={hazard}"]

    def collect(self, tokens):
        guard = self._ready()
        if guard:
            return guard
        fields, bad = parse_kv(tokens)
        if fields is None or len(fields) != 1 or "id" not in fields:
            return [f"ERR ARG {bad if bad else 'id'}"]
        ident = int_field(fields, "id", -1, 1, 1000000)
        if ident is None:
            return ["ERR ARG id"]
        if self.state.status != STATUS_DIVING:
            return ["ERR STATE not-diving"]
        artifact = self.registry.find(ident)
        if artifact is None:
            return [f"ERR ID {ident}"]
        if artifact.collected:
            return [f"ERR COLLECTED id={ident}"]
        free = self.state.capacity - self.state.cargo_weight
        if artifact.weight > free:
            return [f"ERR CAPACITY id={ident} weight={artifact.weight} free={free}"]
        self.journal.record(self.state)
        self.registry.collect(artifact)
        return [f"OK COLLECT id={ident} cargo_count={self.state.cargo_count} cargo_weight={self.state.cargo_weight} cargo_value={self.state.cargo_value}"]

    def surface(self, tokens):
        guard = self._ready()
        if guard:
            return guard
        if tokens:
            return ["ERR ARG surface"]
        if self.state.status != STATUS_DIVING or self.state.dives == 0:
            return ["ERR STATE no-dive"]
        self.journal.record(self.state)
        score = self.state.cargo_value + self.state.cargo_weight * 3 + self.state.dives * 5
        run = self.state.next_run
        self.registry.archive(RunRecord(run, score, self.state.cargo_count,
                                        self.state.cargo_weight, self.state.turn))
        self.state.next_run += 1
        self.state.status = STATUS_SURFACED
        return [f"OK SURFACE run={run} score={score} cargo={self.state.cargo_count} weight={self.state.cargo_weight} turns={self.state.turn}"]

    def rollback(self, tokens):
        guard = self._ready()
        if guard:
            return guard
        fields, bad = parse_kv(tokens)
        if fields is None:
            return [f"ERR ARG {bad}"]
        extra = reject_extra(fields, {"steps"})
        if extra is not None:
            return [f"ERR ARG {extra}"]
        steps = int_field(fields, "steps", 1, 1, 50)
        if steps is None:
            return ["ERR ARG steps"]
        target, error = self.journal.restore(steps)
        if error == "EMPTY":
            return ["ERR EMPTY"]
        if error == "STEPS":
            return [f"ERR STEPS steps={steps} available={self.journal.size()}"]
        self.state = target
        self.registry.bind(target)
        return [f"OK ROLLBACK steps={steps} turn={target.turn} status={target.status} dives={target.dives}"]
