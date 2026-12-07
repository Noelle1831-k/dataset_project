"""Domain entities, status thresholds and integrity fingerprints."""

from dataclasses import dataclass, field

MAX_RISK = 10000
CLEAN_MAX = 3000
SUSPECT_MAX = 7000
OUTLIER_RISK = 9000
MAX_SIZE = 1048576
MAX_FILES = 64
MAX_JOURNAL = 32

STATUS_CLEAN = "CLEAN"
STATUS_SUSPECT = "SUSPECT"
STATUS_INFECTED = "INFECTED"
STATUS_QUARANTINED = "QUARANTINED"


def fingerprint(path, size_kb):
    """Deterministic 6-digit hex fingerprint of a path and size."""
    seed = 0x5AFE
    for ch in path:
        seed = (seed * 131 + ord(ch)) % 0xFFFFFF
    seed = (seed * 257 + size_kb) % 0xFFFFFF
    return "%06x" % seed


def base_status(risk):
    """Map a risk basis-point value onto its fixed status band."""
    if risk <= CLEAN_MAX:
        return STATUS_CLEAN
    if risk <= SUSPECT_MAX:
        return STATUS_SUSPECT
    return STATUS_INFECTED


@dataclass
class ScanRecord:
    rid: str
    path: str
    size_kb: int
    risk: int
    quarantine: int = 0
    digest: str = field(default="")

    def __post_init__(self):
        if self.digest == "":
            self.digest = fingerprint(self.path, self.size_kb)

    def status(self):
        """Effective status, quarantine-aware."""
        if self.quarantine:
            return STATUS_QUARANTINED
        return base_status(self.risk)

    def drifted(self):
        """True when the stored fingerprint no longer matches the payload."""
        return self.digest != fingerprint(self.path, self.size_kb)

    def sealed(self):
        """Integrity-drift flag as the protocol's 0/1 integer."""
        return 1 if self.drifted() else 0


def build_record(rid, path, size_kb, risk):
    """Construct a validated record or raise ValueError."""
    if risk < 0 or risk > MAX_RISK:
        raise ValueError("risk")
    if size_kb < 1 or size_kb > MAX_SIZE:
        raise ValueError("size")
    return ScanRecord(rid, path, size_kb, risk)
