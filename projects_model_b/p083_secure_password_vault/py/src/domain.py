"""Vault entities, strength invariants, and grade constants."""

from dataclasses import dataclass

COMMON_SECRETS = {
    "password", "123456", "qwerty", "admin",
    "letmein", "welcome", "secret", "abc123",
}
GRADES = ("STRONG", "GOOD", "FAIR", "WEAK", "CRITICAL")


@dataclass
class Entry:
    """One immutable-at-publication credential record."""

    ident: str
    vault: str
    service: str
    secret: str
    strength: int
    grade: str
    version: int

    def copy(self):
        return Entry(self.ident, self.vault, self.service, self.secret,
                     self.strength, self.grade, self.version)


def grade_for(score):
    """Map an integer score to a stable uppercase grade."""
    if score >= 7500:
        return "STRONG"
    if score >= 5500:
        return "GOOD"
    if score >= 3500:
        return "FAIR"
    if score >= 1500:
        return "WEAK"
    return "CRITICAL"


def analyze_secret(secret):
    """Compute all integer strength features in one deterministic pass."""
    lower = sum(1 for ch in secret if "a" <= ch <= "z")
    upper = sum(1 for ch in secret if "A" <= ch <= "Z")
    digit = sum(1 for ch in secret if "0" <= ch <= "9")
    symbol = len(secret) - lower - upper - digit
    classes = sum(1 for count in (lower, upper, digit, symbol) if count > 0)
    unique = len(set(secret))
    length = len(secret)
    repeat_count = length - unique
    common = 1 if secret.lower() in COMMON_SECRETS else 0
    repeat_penalty = min(repeat_count * 35, 1200)
    short_penalty = (8 - length) * 150 if length < 8 else 0
    bonus = 500 if classes == 4 and length >= 12 else 0
    score = (min(length, 32) * 120 + classes * 420
             + min(unique, 24) * 80 + bonus
             - repeat_penalty - short_penalty - common * 2000)
    score = max(0, min(10000, score))
    return {
        "length": length, "classes": classes, "unique": unique,
        "repeats": repeat_count, "common": common,
        "strength": score, "grade": grade_for(score),
    }


def make_entry(ident, vault, service, secret, version=1):
    """Build a validated entry from already-checked scalar fields."""
    analysis = analyze_secret(secret)
    return Entry(ident, vault, service, secret, analysis["strength"],
                 analysis["grade"], version)


def grade_valid(value):
    return value in GRADES
