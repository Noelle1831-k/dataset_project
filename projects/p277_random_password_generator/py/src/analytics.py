"""Integer password-strength analysis and cumulative generation statistics."""

from store import AMBIGUOUS


class Stats:
    """Aggregates generated password lengths and scores without floating point."""

    def __init__(self):
        self.total = 0
        self.total_length = 0
        self.length_counts = [0] * 129
        self.min_score = 101
        self.max_score = -1

    def record(self, info):
        self.total += 1
        self.total_length += info["length"]
        if info["length"] <= 128:
            self.length_counts[info["length"]] += 1
        if info["score"] < self.min_score:
            self.min_score = info["score"]
        if info["score"] > self.max_score:
            self.max_score = info["score"]

    def median_length(self):
        if self.total == 0:
            return 0
        target = (self.total + 1) // 2
        seen = 0
        length = 0
        while length <= 128:
            seen += self.length_counts[length]
            if seen >= target:
                return length
            length += 1
        return 0

    def summary(self, profile_count):
        mean = 0 if self.total == 0 else self.total_length // self.total
        low = 0 if self.max_score < 0 else self.min_score
        high = 0 if self.max_score < 0 else self.max_score
        return (profile_count, self.total, mean, self.median_length(), low, high)


def analyze_password(password):
    """Count character classes and derive a bounded integer score."""
    has_upper = False
    has_lower = False
    has_digit = False
    has_symbol = False
    unique = set()
    ambiguous = 0
    adjacent = 0
    index = 0
    while index < len(password):
        ch = password[index]
        if "A" <= ch <= "Z":
            has_upper = True
        elif "a" <= ch <= "z":
            has_lower = True
        elif "0" <= ch <= "9":
            has_digit = True
        else:
            has_symbol = True
        unique.add(ch)
        if ch in AMBIGUOUS:
            ambiguous += 1
        if index > 0 and password[index - 1] == ch:
            adjacent += 1
        index += 1
    class_count = 0
    for present in (has_upper, has_lower, has_digit, has_symbol):
        if present:
            class_count += 1
    score = min(len(password) * 4, 48)
    score += class_count * 8
    score += min(len(unique), 20)
    score -= ambiguous * 3
    score -= adjacent * 5
    if score < 0:
        score = 0
    if score > 100:
        score = 100
    return {
        "length": len(password),
        "score": score,
        "classes": class_count,
        "unique": len(unique),
        "ambiguous": ambiguous,
    }
