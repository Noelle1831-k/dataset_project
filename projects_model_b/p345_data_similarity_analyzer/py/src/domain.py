"""Dataset entities, metric constants, and set invariants."""
from lexer import valid_name, TOKEN_MAX, MAX_TOKENS
METRICS = ("jaccard", "cosine")

class Dataset:
    """Immutable-ish set-valued dataset record."""
    __slots__ = ("name", "tokens")

    def __init__(self, name, tokens):
        self.name = name
        self.tokens = tokens

    def size(self):
        return len(self.tokens)

def normalize_tokens(raw):
    """Validate, deduplicate, and sort field tokens."""
    if len(raw) > MAX_TOKENS:
        return None
    clean = []
    for token in raw:
        if not valid_name(token, TOKEN_MAX):
            return None
        clean.append(token)
    unique = sorted(set(clean))
    if len(unique) == 0:
        return None
    return unique

def build_dataset(name, raw):
    """Build a validated dataset or return None."""
    if not valid_name(name, 16):
        return None
    tokens = normalize_tokens(raw)
    if tokens is None:
        return None
    return Dataset(name, tokens)

def valid_metric(metric):
    return metric in METRICS

def intersection_size(left, right):
    """Count shared fields using the smaller side as the probe set."""
    probe = set(left.tokens)
    count = 0
    for token in right.tokens:
        if token in probe:
            count += 1
    return count

def token_csv(dataset):
    return ",".join(dataset.tokens)
