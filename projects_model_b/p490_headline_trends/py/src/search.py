"""Predicate filtering, multi-key ordering and top-K leaderboards."""

import lexer

SORT_ORDERS = ("heat", "reads", "sent", "id")
FILTER_KEYS = ("cat", "minheat", "sent", "sentv", "order", "limit")
BOARD_KEYS = ("k", "cat")
MINHEAT_MAX = 10 ** 9
LIMIT_MAX = 200
K_MAX = 50


def sort_key(article, order):
    """Build a total-order key so ties never depend on insertion order."""
    heat = article.heat()
    if order == "reads":
        return (-article.reads, -heat, article.hid)
    if order == "sent":
        return (-article.sent, -article.reads, article.hid)
    if order == "id":
        return (article.hid,)
    return (-heat, -article.reads, article.hid)


def sort_articles(articles, order):
    """Return a new list ordered by the requested multi-key comparator."""
    if order not in SORT_ORDERS:
        order = "heat"
    return sorted(articles, key=lambda a: sort_key(a, order))


def matches_sent(value, op, target):
    """Evaluate one sentiment comparison predicate."""
    if op == "lt":
        return value < target
    if op == "le":
        return value <= target
    if op == "eq":
        return value == target
    if op == "ne":
        return value != target
    if op == "ge":
        return value >= target
    return value > target


def _reject_unknown(fields, allowed):
    """Reject keys outside the accepted vocabulary."""
    for key in fields:
        if key not in allowed:
            return lexer.ERR_BAD_ARG
    return None


class SearchEngine:
    """Query surface over the registry: FILTER and LEADERBOARD."""

    def __init__(self, registry):
        self.registry = registry

    def filter(self, fields):
        """FILTER: apply predicates, sort, then truncate to the limit."""
        err = _reject_unknown(fields, FILTER_KEYS)
        if err is not None:
            return ["ERR " + err]
        cat = None
        if "cat" in fields:
            cat, cerr = lexer.decode_category(fields["cat"])
            if cerr is not None:
                return ["ERR " + cerr]
        minheat = 0
        if "minheat" in fields:
            minheat, merr = lexer.decode_bounded(fields["minheat"], 0, MINHEAT_MAX)
            if merr is not None:
                return ["ERR " + merr]
        order = "heat"
        if "order" in fields:
            order, oerr = lexer.decode_choice(fields["order"], SORT_ORDERS)
            if oerr is not None:
                return ["ERR " + oerr]
        limit = 0
        if "limit" in fields:
            limit, lerr = lexer.decode_bounded(fields["limit"], 0, LIMIT_MAX)
            if lerr is not None:
                return ["ERR " + lerr]
        op = None
        target = 0
        if "sent" in fields:
            op, perr = lexer.decode_choice(fields["sent"], lexer.SENT_OPS)
            if perr is not None:
                return ["ERR " + perr]
            if "sentv" not in fields:
                return ["ERR " + lexer.ERR_SYNTAX]
            target, terr = lexer.decode_bounded(fields["sentv"], -100, 100)
            if terr is not None:
                return ["ERR " + terr]
        elif "sentv" in fields:
            return ["ERR " + lexer.ERR_SYNTAX]
        rows = []
        for article in self.registry.all():
            if cat is not None and article.cat != cat:
                continue
            if article.heat() < minheat:
                continue
            if op is not None and not matches_sent(article.sent, op, target):
                continue
            rows.append(article)
        rows = sort_articles(rows, order)
        if limit > 0 and len(rows) > limit:
            rows = rows[:limit]
        lines = ["MARK %d" % len(rows)]
        for article in rows:
            lines.append("ROW " + article.row())
        return lines

    def leaderboard(self, fields):
        """LEADERBOARD: top-K ranking with optional category narrowing."""
        err = _reject_unknown(fields, BOARD_KEYS)
        if err is not None:
            return ["ERR " + err]
        k = 10
        if "k" in fields:
            k, kerr = lexer.decode_bounded(fields["k"], 1, K_MAX)
            if kerr is not None:
                return ["ERR " + kerr]
        cat = None
        if "cat" in fields:
            cat, cerr = lexer.decode_category(fields["cat"])
            if cerr is not None:
                return ["ERR " + cerr]
        pool = self.registry.by_category(cat)
        ranked = sort_articles(pool, "heat")
        if len(ranked) > k:
            ranked = ranked[:k]
        lines = ["BOARD %d" % len(ranked)]
        rank = 0
        for article in ranked:
            rank += 1
            lines.append("TOP %d %s %d %d" % (rank, article.hid, article.heat(), article.reads))
        return lines
