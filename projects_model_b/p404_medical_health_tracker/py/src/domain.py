"""Domain entities, metric vocabulary, and invariant checks."""
from dataclasses import dataclass, field
from typing import Optional

METRIC_ORDER = ("steps", "sleep", "nutrition", "stress", "exercise")
METRIC_RANGES = {
    "steps": (0, 50000),
    "sleep": (0, 1440),
    "nutrition": (0, 10000),
    "stress": (0, 100),
    "exercise": (0, 1440),
}
SEX_VALUES = ("M", "F", "X")
MAX_USERS = 100
MAX_RECORDS = 256
ERR_SYNTAX = "ERR SYNTAX"
ERR_ARG = "ERR ARG"
ERR_RANGE = "ERR RANGE"
ERR_NOT_FOUND = "ERR NOT_FOUND"
ERR_EXISTS = "ERR EXISTS"
ERR_NO_RECORD = "ERR NO_RECORD"
ERR_FULL = "ERR FULL"


@dataclass
class Record:
    """One immutable health measurement in a user's journal."""
    metric: str
    value: int
    seq: int


@dataclass
class User:
    """A registered participant and their measurement history."""
    uid: str
    name: str
    age: int
    sex: str
    records: list[Record] = field(default_factory=list)
    next_seq: int = 1

    def add_record(self, metric: str, value: int) -> Optional[str]:
        """Append a validated measurement or report capacity failure."""
        if len(self.records) >= MAX_RECORDS:
            return ERR_FULL
        self.records.append(Record(metric, value, self.next_seq))
        self.next_seq += 1
        return None

    def latest_record(self, metric: str) -> Optional[Record]:
        """Find the highest-sequence record for a given metric."""
        for record in reversed(self.records):
            if record.metric == metric:
                return record
        return None


def metric_bounds(metric: str) -> Optional[tuple[int, int]]:
    """Return the inclusive integer bounds for a metric name."""
    return METRIC_RANGES.get(metric)


def build_user(uid: str, name: str, age: int, sex: str) -> User:
    """Construct a canonical user after handler validation."""
    return User(uid=uid, name=name, age=age, sex=sex)


def check_metric(metric: str, value: int) -> Optional[str]:
    """Validate a metric name and its integer measurement range."""
    bounds = METRIC_RANGES.get(metric)
    if bounds is None:
        return ERR_ARG
    if value < bounds[0] or value > bounds[1]:
        return ERR_RANGE
    return None
