"""Core data models for the BudgetOptimizer engine."""

MAX_CAT = 16
MAX_CENTS = 10**15


def is_int_token(tok):
    if not tok:
        return False
    body = tok[1:] if tok[0] == '-' else tok
    if not body or not body.isdigit():
        return False
    if len(body) > 1 and body[0] == '0':
        return False
    return len(body) < 20


def to_cents(tok):
    if not is_int_token(tok):
        return None
    return int(tok)


def valid_cat(cat):
    if not cat or len(cat) > MAX_CAT:
        return False
    for ch in cat:
        if not (ch.islower() or ch.isdigit() or ch == '_'):
            return False
    return True


def valid_id(ident):
    if not ident or len(ident) > 12:
        return False
    for ch in ident:
        if not (ch.isalnum() or ch in '-_'):
            return False
    return True


class Entry(object):
    def __init__(self, ident, kind, cat, cents):
        self.id = ident
        self.kind = kind
        self.cat = cat
        self.cents = cents

    def amount(self):
        return -self.cents if self.kind == 'OUT' else self.cents

    def sortkey(self):
        return (-self.cents, self.cat, self.id)


class LedgerAction(object):
    def __init__(self, op, payload):
        self.op = op
        self.payload = payload


def fmt2(value):
    if abs(value) < 1e-9:
        value = 0.0
    if value < 0:
        return '-%.2f' % -value
    return '%.2f' % value


def pct(part, whole):
    """Exact percent of part/whole rounded half away from zero (2 decimals)."""
    if whole == 0:
        return fmt2(0.0)
    scale = whole if whole > 0 else -whole
    num = abs(part) * 100 * 100
    twice = 2 * scale
    q = (num * 2 + scale) // twice
    return fmt2(q / 100.0)
