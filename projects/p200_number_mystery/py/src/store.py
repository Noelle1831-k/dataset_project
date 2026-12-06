"""In-memory level store plus deterministic sequence/answer computation."""

MOD_SEQ = 1000003
MOD_PROD = 1000000007
MAX_LEVELS = 64
MAX_HINTS = 3
MAX_UNDO = 100


class Level:
    """One puzzle level together with its solved state and score."""

    def __init__(self, lid, gen, op, a, b, n):
        self.id = lid
        self.gen = gen
        self.op = op
        self.a = a
        self.b = b
        self.n = n
        self.seq = build_sequence(gen, a, b, n)
        self.answer = compute_answer(op, self.seq)
        self.solved = False
        self.attempts = 0
        self.hints = 0
        self.score = 0

    def snapshot(self):
        return (self.solved, self.attempts, self.hints, self.score)

    def restore(self, snap):
        self.solved = snap[0]
        self.attempts = snap[1]
        self.hints = snap[2]
        self.score = snap[3]


def build_sequence(gen, a, b, n):
    """Generate the puzzle sequence for the requested rule."""
    seq = []
    if gen == "LIN":
        cur = a % MOD_SEQ
        for _ in range(n):
            seq.append(cur)
            cur = (cur + b) % MOD_SEQ
    elif gen == "ALT":
        for i in range(n):
            half = i // 2
            if i % 2 == 0:
                val = a + half * b
            else:
                val = a - (half + 1) * b
            seq.append(abs(val) % MOD_SEQ)
    elif gen == "GEO":
        cur = a % MOD_SEQ
        mult = b % 97 + 1
        for _ in range(n):
            seq.append(cur)
            cur = (cur * mult) % MOD_SEQ
    else:
        first = a % MOD_SEQ
        second = (a + b) % MOD_SEQ
        for i in range(n):
            if i == 0:
                seq.append(first)
            elif i == 1:
                seq.append(second)
            else:
                seq.append((seq[i - 1] + seq[i - 2]) % MOD_SEQ)
    return seq


def compute_answer(op, seq):
    """Reduce the sequence to the mystery answer for the requested operator."""
    if op == "SUM":
        total = 0
        for value in seq:
            total += value
        return total
    if op == "PRODX":
        prod = 1 % MOD_PROD
        for value in seq:
            prod = (prod * (value % MOD_PROD)) % MOD_PROD
        return prod
    if op == "MAXGAP":
        best = 0
        for i in range(1, len(seq)):
            gap = abs(seq[i] - seq[i - 1])
            if gap > best:
                best = gap
        return best
    count = 0
    for value in seq:
        if value % 2 == 0:
            count += 1
    return count


class Store:
    """Dictionary-backed level registry with stable ascending-id ordering."""

    def __init__(self):
        self.levels = {}
        self.history = []

    def count(self):
        return len(self.levels)

    def has(self, lid):
        return lid in self.levels

    def get(self, lid):
        return self.levels.get(lid)

    def add(self, level):
        self.levels[level.id] = level

    def remove(self, lid):
        if lid in self.levels:
            del self.levels[lid]

    def ids(self):
        return sorted(self.levels.keys())

    def ordered(self):
        return [self.levels[key] for key in self.ids()]

    def solved(self):
        return [lv for lv in self.ordered() if lv.solved]

    def totals(self):
        hints = 0
        attempts = 0
        score = 0
        for lv in self.ordered():
            hints += lv.hints
            attempts += lv.attempts
            score += lv.score
        return score, hints, attempts
