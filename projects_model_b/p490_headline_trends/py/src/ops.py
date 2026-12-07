"""Stateful mutation operations, policy guards and heat alert triggers."""

import domain
import lexer
from registry import Registry
from journal import JournalLog

ALERT_THRESHOLD = 500000

REG_KEYS = ("id", "cat", "sent", "reads", "shares")
UPD_KEYS = ("id", "cat", "sent", "reads", "shares")


def _alerts(article):
    """Policy hook: emit a heat alert when an article crosses the threshold."""
    heat = article.heat()
    if heat >= ALERT_THRESHOLD:
        return ["ALERT HOT %s %d" % (article.hid, heat)]
    return []


def _reject_unknown(fields, allowed):
    """Reject keys outside the command's accepted vocabulary."""
    for key in fields:
        if key not in allowed:
            return lexer.ERR_BAD_ARG
    return None


class OperationEngine:
    """Applies create/update/remove/rollback against a registry and journal."""

    def __init__(self, registry=None, journal=None):
        self.registry = registry if registry is not None else Registry()
        self.journal = journal if journal is not None else JournalLog()

    def register(self, fields):
        """REGISTER: create a new article and journal the creation."""
        err = _reject_unknown(fields, REG_KEYS)
        if err is not None:
            return ["ERR " + err]
        missing = lexer.require_keys(fields, REG_KEYS)
        if missing is not None:
            return ["ERR " + missing]
        hid = fields["id"]
        cat, cerr = lexer.decode_category(fields["cat"])
        if cerr is not None:
            return ["ERR " + cerr]
        sent, serr = lexer.decode_bounded(fields["sent"], domain.SENT_MIN, domain.SENT_MAX)
        if serr is not None:
            return ["ERR " + serr]
        reads, rerr = lexer.decode_bounded(fields["reads"], 0, domain.READS_MAX)
        if rerr is not None:
            return ["ERR " + rerr]
        shares, xerr = lexer.decode_bounded(fields["shares"], 0, domain.SHARES_MAX)
        if xerr is not None:
            return ["ERR " + xerr]
        article, aerr = domain.build_article(hid, cat, sent, reads, shares)
        if aerr is not None:
            return ["ERR " + aerr]
        if not self.registry.add(article):
            return ["ERR DUP_ID"]
        self.journal.record_register(article)
        lines = ["OK REGISTERED %s heat=%d" % (hid, article.heat())]
        return lines + _alerts(article)

    def update(self, fields):
        """UPDATE: mutate only the supplied fields, journaling the prior state."""
        err = _reject_unknown(fields, UPD_KEYS)
        if err is not None:
            return ["ERR " + err]
        if "id" not in fields:
            return ["ERR " + lexer.ERR_SYNTAX]
        hid = fields["id"]
        article = self.registry.get(hid)
        if article is None:
            return ["ERR NOT_FOUND"]
        sent = article.sent
        reads = article.reads
        shares = article.shares
        cat = article.cat
        if "cat" in fields:
            cat, cerr = lexer.decode_category(fields["cat"])
            if cerr is not None:
                return ["ERR " + cerr]
        if "sent" in fields:
            sent, serr = lexer.decode_bounded(fields["sent"], domain.SENT_MIN, domain.SENT_MAX)
            if serr is not None:
                return ["ERR " + serr]
        if "reads" in fields:
            reads, rerr = lexer.decode_bounded(fields["reads"], 0, domain.READS_MAX)
            if rerr is not None:
                return ["ERR " + rerr]
        if "shares" in fields:
            shares, xerr = lexer.decode_bounded(fields["shares"], 0, domain.SHARES_MAX)
            if xerr is not None:
                return ["ERR " + xerr]
        if not domain.valid_bounds(sent, reads, shares):
            return ["ERR " + lexer.ERR_BAD_ARG]
        before = article.snapshot()
        article.cat = cat
        article.sent = sent
        article.reads = reads
        article.shares = shares
        self.journal.record_update(article, before)
        lines = ["OK UPDATED %s heat=%d" % (hid, article.heat())]
        return lines + _alerts(article)

    def remove(self, fields):
        """REMOVE: delete an article and journal the snapshot for replay."""
        err = _reject_unknown(fields, ("id",))
        if err is not None:
            return ["ERR " + err]
        if "id" not in fields:
            return ["ERR " + lexer.ERR_SYNTAX]
        hid = fields["id"]
        article = self.registry.get(hid)
        if article is None:
            return ["ERR NOT_FOUND"]
        self.registry.remove(hid)
        self.journal.record_remove(article)
        return ["OK REMOVED " + hid]

    def rollback(self, fields):
        """ROLLBACK: reverse-replay the last n journal entries."""
        err = _reject_unknown(fields, ("n",))
        if err is not None:
            return ["ERR " + err]
        raw = fields.get("n")
        if raw is None:
            n = 1
        else:
            n, nerr = lexer.decode_bounded(raw, 1, self.journal.cap)
            if nerr is not None:
                return ["ERR " + nerr]
        hint = self.journal.replay_hint(n)
        if hint is not None:
            return ["ERR " + hint]
        applied = 0
        while applied < n:
            entry = self.journal.pop()
            if entry is None:
                break
            self._undo(entry)
            applied += 1
        return ["OK ROLLBACK %d depth=%d" % (applied, self.journal.depth())]

    def _undo(self, entry):
        """Reverse one journal entry against the live registry."""
        kind = entry["kind"]
        hid = entry["hid"]
        if kind == "reg":
            self.registry.remove(hid)
            return
        if kind == "upd":
            article = self.registry.get(hid)
            if article is not None:
                article.restore(entry["before"])
            return
        if kind == "rem":
            snap = entry["snap"]
            article = domain.Article(
                snap["hid"], snap["cat"], snap["sent"], snap["reads"], snap["shares"]
            )
            article.state = snap["state"]
            if not self.registry.has(hid):
                self.registry.force_add(article)
