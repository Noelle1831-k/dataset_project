"""Domain entities, identifier rules, and table invariants."""
from dataclasses import dataclass
import copy

from lexer import CliError, COL_RE, ID_RE

ST_OK = "OK"
ST_SYNTAX = "SYNTAX"
ST_ARG = "ARG"
ST_NOT_FOUND = "NOT_FOUND"
ST_RANGE = "RANGE"
MAX_COLUMNS = 8
MAX_SNAPSHOTS = 128


def check_identity(text):
    """Validate a table id or display name."""
    if not ID_RE.fullmatch(text or ""):
        raise CliError(ST_ARG)
    return text


def check_columns(columns):
    """Validate a compact, unique column schema."""
    if not 1 <= len(columns) <= MAX_COLUMNS:
        raise CliError(ST_ARG)
    if any(not COL_RE.fullmatch(col) for col in columns):
        raise CliError(ST_ARG)
    if len(set(columns)) != len(columns):
        raise CliError(ST_ARG)
    return list(columns)


@dataclass
class Dataset:
    """An ordered integer table with a monotonic revision counter."""

    ident: str
    name: str
    columns: list
    rows: list
    version: int = 1

    @classmethod
    def build(cls, ident, name, columns):
        """Build a validated dataset."""
        return cls(check_identity(ident), check_identity(name),
                   check_columns(columns), [])

    def width(self):
        """Return the fixed number of columns."""
        return len(self.columns)

    def add_row(self, values):
        """Append one width-checked row and bump the revision."""
        if len(values) != self.width():
            raise CliError(ST_ARG)
        self.rows.append([int(value) for value in values])
        self.version += 1

    def replace_rows(self, rows):
        """Replace all rows and bump the revision."""
        checked = []
        for row in rows:
            if len(row) != self.width():
                raise CliError(ST_ARG)
            checked.append([int(value) for value in row])
        self.rows = checked
        self.version += 1

    def copy_rows(self):
        """Return a detached row matrix suitable for a snapshot."""
        return copy.deepcopy(self.rows)
