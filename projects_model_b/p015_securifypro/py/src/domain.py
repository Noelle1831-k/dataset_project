"""Security asset entities, status constants, and invariant checks."""

from dataclasses import dataclass

KINDS = ("HOST", "SERVER", "NETWORK", "IDENTITY", "DATA")
SAFE = "SAFE"
WATCH = "WATCH"
ALERT = "ALERT"
STATUSES = (SAFE, WATCH, ALERT)
RISK_CAP = 10000


@dataclass
class Asset:
    """One monitored security asset with exact integer posture inputs."""

    asset_id: str
    kind: str
    criticality: int
    exposure: int
    threat: int

    def risk(self):
        """Compute the capped integer risk score."""
        score = self.criticality * 900 + self.exposure // 2 + self.threat * 15
        return score if score < RISK_CAP else RISK_CAP

    def status(self):
        """Classify a risk score against fixed alert thresholds."""
        score = self.risk()
        if score >= 7000:
            return ALERT
        if score >= 4000:
            return WATCH
        return SAFE

    def clone(self):
        """Create an independent pre-image for the journal."""
        return Asset(self.asset_id, self.kind, self.criticality, self.exposure, self.threat)


def normalize_kind(raw):
    """Return an uppercase kind without leaking arbitrary text."""
    value = raw.upper()
    return value if value in KINDS else None


def make_asset(asset_id, kind, criticality, exposure, threat):
    """Build and validate an entity at the domain boundary."""
    asset = Asset(asset_id, kind, criticality, exposure, threat)
    if not invariant_ok(asset):
        return None
    return asset


def invariant_ok(asset):
    """Check all domain ranges and canonical enums in one place."""
    if asset.kind not in KINDS:
        return False
    if not 1 <= asset.criticality <= 5:
        return False
    if not 0 <= asset.exposure <= 10000:
        return False
    if not 0 <= asset.threat <= 100:
        return False
    return True


def classify(score):
    """Map a raw score to a status label."""
    if score >= 7000:
        return ALERT
    if score >= 4000:
        return WATCH
    return SAFE
