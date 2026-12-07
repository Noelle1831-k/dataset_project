"""Domain entities, severity policy and invariant helpers."""

from dataclasses import dataclass, field

SEV_WEIGHTS = {"LOW": 20, "MED": 45, "HIGH": 75, "CRIT": 100}
SEV_ORDER = ("LOW", "MED", "HIGH", "CRIT")
OPEN = "open"
CLOSED = "closed"
MAX_ASSETS = 512
MAX_FINDINGS = 2048


@dataclass
class Finding:
    """A single vulnerability observation on one asset."""

    asset_id: str
    cve: str
    sev: str
    cvss: int
    status: str = OPEN

    def risk(self):
        return (self.cvss * SEV_WEIGHTS[self.sev]) // 100


@dataclass
class Asset:
    """A scanned host with its own finding set."""

    asset_id: str
    host: str
    crit: int = 50
    findings: dict = field(default_factory=dict)

    def open_rows(self):
        rows = []
        for cve in sorted(self.findings):
            row = self.findings[cve]
            if row.status == OPEN:
                rows.append(row)
        return rows

    def closed_count(self):
        return len(self.findings) - len(self.open_rows())

    def risk(self):
        total = 0
        for row in self.open_rows():
            total += row.risk()
        return total

    def posture(self):
        return max(0, 100 - self.risk())

    def top_severity(self):
        best = None
        for row in self.open_rows():
            weight = SEV_WEIGHTS[row.sev]
            if best is None or weight > SEV_WEIGHTS[best]:
                best = row.sev
        return best if best is not None else "NONE"


def validate_asset(raw_id, raw_host, raw_crit):
    """Build an Asset or raise ValueError carrying an ERR code."""
    if raw_id is None or raw_host is None:
        raise ValueError("ARG")
    if raw_crit is None:
        return Asset(raw_id, raw_host, 50)
    return Asset(raw_id, raw_host, raw_crit)


def validate_finding(asset_id, cve, sev, cvss):
    """Build a Finding or raise ValueError carrying an ERR code."""
    if asset_id is None or cve is None or sev is None or cvss is None:
        raise ValueError("ARG")
    return Finding(asset_id, cve, sev, cvss)


def is_full_assets(count):
    return count >= MAX_ASSETS


def is_full_findings(count):
    return count >= MAX_FINDINGS
