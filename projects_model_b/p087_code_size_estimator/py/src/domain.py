"""Domain values, invariants, and derived code-size measurements."""

from dataclasses import dataclass

LANGUAGES = ("C", "CPP", "PY", "JS", "GO", "RS", "JAVA", "TS", "OTHER")
FIELDS = ("loc", "comments", "blanks", "deps")
STATUSES = ("EMPTY", "SMALL", "MEDIUM", "LARGE")
LIMIT = 1_000_000
CAPACITY = 512


@dataclass
class Module:
    """An immutable source-module estimate."""

    id: str
    lang: str
    loc: int
    comments: int
    blanks: int
    deps: int

    @property
    def total(self):
        return self.loc + self.comments + self.blanks

    @property
    def status(self):
        return status_for(self.loc)

    @property
    def density(self):
        return density_for(self.loc, self.total)


def status_for(loc):
    """Classify a module by effective source lines."""
    if loc == 0:
        return "EMPTY"
    if loc <= 500:
        return "SMALL"
    if loc <= 2000:
        return "MEDIUM"
    return "LARGE"


def density_for(loc, total):
    """Return code density in basis points using non-negative floor division."""
    if total <= 0:
        return 0
    return (loc * 10000) // total


def normalize_lang(raw):
    """Decode a case-insensitive language name, or None when unsupported."""
    lang = raw.upper()
    return lang if lang in LANGUAGES else None


def build_module(record_id, lang, values):
    """Build a Module only when every numeric invariant holds."""
    if not record_id or normalize_lang(lang) is None:
        return None
    for field in FIELDS:
        value = values.get(field)
        if value is None or value < 0 or value > LIMIT:
            return None
    return Module(
        record_id,
        normalize_lang(lang),
        values["loc"],
        values["comments"],
        values["blanks"],
        values["deps"],
    )
