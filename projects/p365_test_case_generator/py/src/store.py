"""Suite/case containers and the deterministic expectation oracle."""

MAX_SUITES = 8
MAX_CASES = 24
MAX_HISTORY = 32
MAX_ARITY = 4
MAX_WEIGHT = 10000
MODULUS = 10007


def expect_of(args):
    acc = 0
    for v in args:
        av = v if v >= 0 else -v
        sign = 1 if v >= 0 else 0
        acc = (acc * 131 + av + sign * 3 + 7) % MODULUS
    t = acc
    steps = 0
    while t > 0:
        acc = (acc + t % 10) % MODULUS
        t //= 10
        steps += 1
        if steps >= 5:
            break
    return acc


class Case:
    def __init__(self, cid, kind, weight, args):
        self.cid = cid
        self.kind = kind
        self.weight = weight
        self.args = list(args)
        self.expected = expect_of(self.args)

    def clone(self):
        return Case(self.cid, self.kind, self.weight, self.args)


class Suite:
    def __init__(self, name, arity, lo, hi):
        self.name = name
        self.arity = arity
        self.lo = lo
        self.hi = hi
        self.next_id = 1
        self.cases = []

    def find(self, cid):
        for c in self.cases:
            if c.cid == cid:
                return c
        return None

    def new_cid(self):
        return "C" + str(self.next_id)

    def clone(self):
        s = Suite(self.name, self.arity, self.lo, self.hi)
        s.next_id = self.next_id
        s.cases = [c.clone() for c in self.cases]
        return s


class Store:
    def __init__(self):
        self.suites = []

    def find(self, name):
        for s in self.suites:
            if s.name == name:
                return s
        return None

    def put(self, suite):
        if len(self.suites) >= MAX_SUITES:
            return False
        self.suites.append(suite)
        return True

    def clone(self):
        out = Store()
        out.suites = [s.clone() for s in self.suites]
        return out
