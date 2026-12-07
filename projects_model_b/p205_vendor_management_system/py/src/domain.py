"""Vendor entity model, status constants, builders and invariants."""

MAX_NAME = 32
MAX_CATEGORY = 20
MAX_ID = 20
SPEND_MAX = 10000000
SCORE_MAX = 100
TIER_MIN = 1
TIER_MAX = 4

STATUS_ACTIVE = "ACTIVE"
STATUS_PROBATION = "PROBATION"
STATUS_SUSPENDED = "SUSPENDED"
ALL_STATUS = (STATUS_ACTIVE, STATUS_PROBATION, STATUS_SUSPENDED)
TIER_RISK = {1: 5, 2: 12, 3: 20, 4: 30}
UPDATE_FIELDS = ("name", "tier", "category", "spend", "status", "reason")


class Vendor:
    """Mutable vendor record with a bounded rating history."""

    __slots__ = ("vid", "name", "tier", "category", "spend", "status",
                 "scores", "seq")

    def __init__(self, vid, name, tier, category, spend, seq):
        self.vid = vid
        self.name = name
        self.tier = tier
        self.category = category
        self.spend = spend
        self.status = STATUS_ACTIVE
        self.scores = []
        self.seq = seq

    def copy(self):
        """Deep-enough copy used for journal snapshots."""
        clone = Vendor(self.vid, self.name, self.tier, self.category,
                       self.spend, self.seq)
        clone.status = self.status
        clone.scores = list(self.scores)
        return clone

    def perf(self):
        """Floor mean of recorded scores, zero when unrated."""
        total = 0
        for value in self.scores:
            total += value
        if len(self.scores) == 0:
            return 0
        return total // len(self.scores)

    def risk(self):
        """Deterministic integer risk index in 0..100."""
        spend_index = self.spend // 50000
        if spend_index > 30:
            spend_index = 30
        penalty = (SCORE_MAX - self.perf()) // 4
        raw = TIER_RISK[self.tier] + spend_index + penalty
        if raw > 100:
            return 100
        return raw

    def clone_fields(self):
        """Serializable field view for output lines."""
        return {
            "id": self.vid,
            "name": self.name,
            "tier": self.tier,
            "category": self.category,
            "spend": self.spend,
            "status": self.status,
            "perf": self.perf(),
            "risk": self.risk(),
        }


def build_vendor(vid, name, tier, category, spend, seq):
    """Construct a vendor after caller-side validation."""
    return Vendor(vid, name, tier, category, spend, seq)


def valid_status(text):
    """Return True when text is a known lifecycle status."""
    return text in ALL_STATUS


def status_rank(status):
    """Ordering weight used for stable tie-breaks."""
    if status == STATUS_ACTIVE:
        return 0
    if status == STATUS_PROBATION:
        return 1
    return 2


def check_rating_policy(status):
    """Return an error code when the vendor may not be rated."""
    if status == STATUS_SUSPENDED:
        return "POLICY"
    return None


def next_status(current, score, spend, scores):
    """Apply the two-tier performance policy after a rating."""
    low_count = 0
    for value in scores:
        if value < 40:
            low_count += 1
    if low_count >= 2 and spend >= 100000:
        return STATUS_SUSPENDED
    if score < 40:
        return STATUS_PROBATION
    if current == STATUS_PROBATION and score >= 60:
        return STATUS_ACTIVE
    return current
