"""Stateful security operations with policy checks and journaling."""

from lexer import parse_bounded, parse_enum, parse_id, reject_unknown, require_keys
from domain import KINDS, STATUSES, make_asset, normalize_kind
from metrics import alert_count


MUTATION_KEYS = ("kind", "criticality", "exposure", "threat")


class OperationEngine:
    """Apply validated asset mutations and expose rollback semantics."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pairs):
        """Create a unique asset after validating every supplied field."""
        allowed = ("id", "kind", "criticality", "exposure", "threat")
        for check in (reject_unknown(pairs, allowed),
                      require_keys(pairs, ("id", "kind", "criticality", "exposure"))):
            if check is not None:
                return None, check
        asset_id, error = parse_id(pairs["id"])
        if error is not None:
            return None, error
        kind = normalize_kind(pairs["kind"])
        if kind is None:
            return None, "VALUE"
        criticality, error = parse_bounded(pairs, "criticality", 1, 5)
        if error is not None:
            return None, error
        exposure, error = parse_bounded(pairs, "exposure", 0, 10000)
        if error is not None:
            return None, error
        threat, error = parse_bounded(pairs, "threat", 0, 100, 0)
        if error is not None:
            return None, error
        if self.registry.contains(asset_id):
            return None, "DUP"
        asset = make_asset(asset_id, kind, criticality, exposure, threat)
        if asset is None:
            return None, "VALUE"
        self.journal.record("REGISTER", asset_id, None)
        self.registry.put(asset)
        line = "REGISTERED id={} risk={} status={} alerts={}".format(
            asset_id, asset.risk(), asset.status(), alert_count(self.registry))
        return [line], None

    def update(self, pairs):
        """Replace selected fields while preserving an exact pre-image."""
        allowed = ("id",) + MUTATION_KEYS
        for check in (reject_unknown(pairs, allowed), require_keys(pairs, ("id",))):
            if check is not None:
                return None, check
        if not any(key in pairs for key in MUTATION_KEYS):
            return None, "ARG"
        asset_id, error = parse_id(pairs["id"])
        if error is not None:
            return None, error
        current = self.registry.get(asset_id)
        if current is None:
            return None, "NOTFOUND"
        kind = current.kind
        criticality = current.criticality
        exposure = current.exposure
        threat = current.threat
        if "kind" in pairs:
            kind = normalize_kind(pairs["kind"])
            if kind is None:
                return None, "VALUE"
        for key, low, high in (("criticality", 1, 5), ("exposure", 0, 10000), ("threat", 0, 100)):
            if key in pairs:
                value, error = parse_bounded(pairs, key, low, high)
                if error is not None:
                    return None, error
                if key == "criticality":
                    criticality = value
                elif key == "exposure":
                    exposure = value
                else:
                    threat = value
        asset = make_asset(asset_id, kind, criticality, exposure, threat)
        if asset is None:
            return None, "VALUE"
        self.journal.record("UPDATE", asset_id, current.clone())
        self.registry.put(asset)
        line = "UPDATED id={} risk={} status={} alerts={}".format(
            asset_id, asset.risk(), asset.status(), alert_count(self.registry))
        return [line], None

    def remove(self, pairs):
        """Delete an asset and archive its pre-image for replay."""
        for check in (reject_unknown(pairs, ("id",)), require_keys(pairs, ("id",))):
            if check is not None:
                return None, check
        asset_id, error = parse_id(pairs["id"])
        if error is not None:
            return None, error
        current = self.registry.get(asset_id)
        if current is None:
            return None, "NOTFOUND"
        self.journal.record("REMOVE", asset_id, current.clone())
        self.registry.remove(asset_id)
        return ["REMOVED id={} alerts={}".format(asset_id, alert_count(self.registry))], None

    def rollback(self, pairs):
        """Replay inverse pre-images from newest to oldest."""
        if reject_unknown(pairs, ("n",)) is not None:
            return None, "FIELD"
        steps, error = parse_bounded(pairs, "n", 1, 1000000, 1)
        if error is not None:
            return None, error
        if self.journal.size() == 0:
            return None, "EMPTY"
        replayed = 0
        while replayed < steps and self.journal.size() > 0:
            entry = self.journal.pop()
            before = entry["before"]
            if before is None:
                self.registry.remove(entry["asset_id"])
            else:
                self.registry.put(before)
            replayed += 1
        line = "ROLLED_BACK n={} remaining={}".format(replayed, self.journal.size())
        return [line], None
