"""Domain entities, limits and integer arithmetic invariants."""

MAX_DATASETS = 32
MAX_ROWS = 300
MIN_K = 1
MAX_K = 15
FEATURE_MIN = -1000
FEATURE_MAX = 1000
LABEL_MIN = -1000
LABEL_MAX = 1000


class Row:
    """One labelled observation; index preserves insertion order."""

    __slots__ = ("feats", "label", "index")

    def __init__(self, feats, label, index):
        self.feats = list(feats)
        self.label = label
        self.index = index

    def clone(self):
        """Copy a row so snapshots never alias live state."""
        return Row(self.feats, self.label, self.index)


class Dataset:
    """Registered dataset with training/evaluation bookkeeping."""

    __slots__ = ("ident", "target", "k", "rows", "trained", "mae_bp", "exact", "has_eval")

    def __init__(self, ident, target, k):
        self.ident = ident
        self.target = target
        self.k = k
        self.rows = []
        self.trained = False
        self.mae_bp = 0
        self.exact = 0
        self.has_eval = False

    def width(self):
        """Feature width implied by the first stored row, 0 when empty."""
        return len(self.rows[0].feats) if self.rows else 0

    def clone(self):
        """Deep copy used by the journal before mutating operations."""
        copy = Dataset(self.ident, self.target, self.k)
        copy.rows = [row.clone() for row in self.rows]
        copy.trained = self.trained
        copy.mae_bp = self.mae_bp
        copy.exact = self.exact
        copy.has_eval = self.has_eval
        return copy

    def adopt(self, other):
        """Restore fields from a snapshot while keeping the object identity."""
        self.target = other.target
        self.k = other.k
        self.rows = [row.clone() for row in other.rows]
        self.trained = other.trained
        self.mae_bp = other.mae_bp
        self.exact = other.exact
        self.has_eval = other.has_eval

    def invalidate(self):
        """Drop any trained/evaluated result after the data changes."""
        self.trained = False
        self.mae_bp = 0
        self.exact = 0
        self.has_eval = False


def round_half_away(numerator, denominator):
    """Integer division rounded half away from zero, sign handled explicitly."""
    if denominator <= 0:
        return 0
    negative = numerator < 0
    absolute = -numerator if negative else numerator
    value = (2 * absolute + denominator) // (2 * denominator)
    return -value if negative else value


def check_new_dataset(ident, target, k, existing):
    """Return a status code string or None for a fresh dataset request."""
    if ident is None or target is None or k is None:
        return "BAD_ARG"
    if ident in existing:
        return "EXISTS"
    if len(existing) >= MAX_DATASETS:
        return "LIMIT"
    return None


def check_new_row(dataset, feats, label):
    """Validate a candidate row against dataset invariants."""
    if feats is None or label is None:
        return "BAD_ARG"
    if len(dataset.rows) >= MAX_ROWS:
        return "LIMIT"
    width = dataset.width()
    if width and len(feats) != width:
        return "BAD_ARG"
    return None
