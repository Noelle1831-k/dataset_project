"""Vault entities, deterministic strength scoring, and indexing."""

HASH_MOD = 1000000007
HASH_BASE = 131


class Entry:
    def __init__(self, ident, service, username, password):
        self.id = ident
        self.service = service
        self.username = username
        self.password = password
        self.score = score_password(password)
        self.fingerprint = fingerprint(password)

    def copy(self):
        return Entry(self.id, self.service, self.username, self.password)


def score_password(password):
    n = len(password)
    seen = set(password)
    distinct = len(seen)
    lower_flag = any("a" <= ch <= "z" for ch in password)
    upper_flag = any("A" <= ch <= "Z" for ch in password)
    digit_flag = any("0" <= ch <= "9" for ch in password)
    symbol_flag = any(not ch.isalnum() for ch in password)
    classes = int(lower_flag) + int(upper_flag) + int(digit_flag) + int(symbol_flag)
    length_points = 4 * n if n <= 12 else 48 + 2 * (n - 12)
    distinct_points = 2 * min(distinct, 16)
    class_points = 6 * classes
    repeat_penalty = 3 * (n - distinct)
    score = length_points + distinct_points + class_points - repeat_penalty
    return max(0, min(100, score))


def fingerprint(password):
    total = 0
    for ch in password:
        total = (total * HASH_BASE + ord(ch)) % HASH_MOD
    return total


class Vault:
    def __init__(self):
        self.entries = {}

    def contains(self, ident):
        return ident in self.entries

    def get(self, ident):
        return self.entries.get(ident)

    def put(self, entry):
        self.entries[entry.id] = entry

    def remove(self, ident):
        self.entries.pop(ident, None)

    def all_entries(self):
        return [self.entries[key] for key in sorted(self.entries)]

    def count(self):
        return len(self.entries)
