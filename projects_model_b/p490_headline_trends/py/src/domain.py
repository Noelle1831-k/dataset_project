"""Article domain entities, status constants and heat invariants."""

CATEGORIES = ("politics", "business", "tech", "sports", "science", "culture")
SENT_MIN = -100
SENT_MAX = 100
READS_MAX = 1000000
SHARES_MAX = 1000000
HEAT_CAP = 10 ** 9

STATE_ACTIVE = "active"
STATE_ARCHIVED = "archived"


class Article:
    """Mutable trending-article entity with a deterministic heat score."""

    __slots__ = ("hid", "cat", "sent", "reads", "shares", "state")

    def __init__(self, hid, cat, sent, reads, shares):
        self.hid = hid
        self.cat = cat
        self.sent = sent
        self.reads = reads
        self.shares = shares
        self.state = STATE_ACTIVE

    def heat(self):
        """Integer heat: (reads + 3*shares) * (10000 + 50*sent) / 10000."""
        engagement = self.reads + 3 * self.shares
        bias = 10000 + 50 * self.sent
        return (engagement * bias) // 10000

    def snapshot(self):
        """Plain dict copy used by the rollback journal."""
        return {
            "hid": self.hid,
            "cat": self.cat,
            "sent": self.sent,
            "reads": self.reads,
            "shares": self.shares,
            "state": self.state,
        }

    def restore(self, snap):
        """Reapply a snapshot dict onto this entity."""
        self.cat = snap["cat"]
        self.sent = snap["sent"]
        self.reads = snap["reads"]
        self.shares = snap["shares"]
        self.state = snap["state"]

    def row(self):
        """Canonical FILTER output row."""
        return "%s %s %d %d %d %d" % (
            self.hid, self.cat, self.sent, self.reads, self.shares, self.heat()
        )


def valid_hid(hid):
    """Article ids: 2..24 chars, alnum plus dash/underscore, must start alnum."""
    if hid is None:
        return False
    if len(hid) < 2 or len(hid) > 24:
        return False
    if not (hid[0].isalnum() and hid[0].isascii()):
        return False
    for ch in hid:
        if not ch.isascii():
            return False
        if not (ch.isalnum() or ch in "-_"):
            return False
    return True


def valid_bounds(sent, reads, shares):
    """Check the integer domain invariants before mutation."""
    if sent < SENT_MIN or sent > SENT_MAX:
        return False
    if reads < 0 or reads > READS_MAX:
        return False
    if shares < 0 or shares > SHARES_MAX:
        return False
    return True


def build_article(hid, cat, sent, reads, shares):
    """Construct a validated article or return (None, ERR_BAD_ARG)."""
    if not valid_hid(hid):
        return None, "BAD_ARG"
    if cat not in CATEGORIES:
        return None, "BAD_ARG"
    if not valid_bounds(sent, reads, shares):
        return None, "BAD_ARG"
    if not (isinstance(hid, str) and isinstance(cat, str)):
        return None, "BAD_ARG"
    return Article(hid, cat, sent, reads, shares), None
