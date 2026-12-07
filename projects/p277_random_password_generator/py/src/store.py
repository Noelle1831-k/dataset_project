"""Profile storage, character pools and the deterministic xorshift32 stream."""

MAX_PROFILES = 64
DEFAULT_SEED = 20260401

UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
LOWER = "abcdefghijklmnopqrstuvwxyz"
DIGITS = "0123456789"
SYMBOLS = "!@#$%^&*()-_=+[]{};:,.?/"
AMBIGUOUS = "Il1O0o"


class Profile:
    """One immutable-by-convention configuration record."""

    def __init__(self, name, length, classes, noambig):
        self.name = name
        self.length = length
        self.classes = classes
        self.noambig = noambig

    def copy(self):
        return Profile(self.name, self.length, self.classes, self.noambig)


class Store:
    """Owns profiles plus the integer-only pseudo-random state."""

    def __init__(self):
        self.profiles = []
        self.seed = DEFAULT_SEED
        self.prng = DEFAULT_SEED

    def find(self, name):
        for profile in self.profiles:
            if profile.name == name:
                return profile
        return None

    def remove(self, name):
        for index in range(len(self.profiles)):
            if self.profiles[index].name == name:
                del self.profiles[index]
                return True
        return False

    def upsert(self, profile):
        for index in range(len(self.profiles)):
            if self.profiles[index].name == profile.name:
                self.profiles[index] = profile.copy()
                return
        if len(self.profiles) < MAX_PROFILES:
            self.profiles.append(profile.copy())

    def reset_seed(self, seed):
        self.seed = seed
        self.prng = seed & 0xFFFFFFFF

    def next_rand(self):
        value = self.prng
        value ^= (value << 13) & 0xFFFFFFFF
        value ^= value >> 17
        value ^= (value << 5) & 0xFFFFFFFF
        self.prng = value & 0xFFFFFFFF
        return self.prng

    def rand_below(self, bound):
        if bound <= 0:
            return 0
        return self.next_rand() % bound


def class_pool(mask, bit, noambig):
    """Return the active character pool for one class bit."""
    if bit == 1:
        pool = UPPER
    elif bit == 2:
        pool = LOWER
    elif bit == 4:
        pool = DIGITS
    else:
        pool = SYMBOLS
    if (mask & bit) == 0:
        return ""
    if noambig == 0:
        return pool
    filtered = ""
    for ch in pool:
        if ch not in AMBIGUOUS:
            filtered += ch
    return filtered


def combined_pool(mask, noambig):
    """Concatenate selected pools in the fixed u,l,d,s order."""
    result = ""
    for bit in (1, 2, 4, 8):
        result += class_pool(mask, bit, noambig)
    return result


def pool_size(mask, noambig):
    return len(combined_pool(mask, noambig))
