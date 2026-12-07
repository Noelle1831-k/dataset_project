"""Stateful BookTrack operations and domain policy enforcement."""

from dataclasses import replace

import metrics
import search
from domain import (STATUS_READ, STATUS_READING, STATUS_WANT, entry_pct,
                    make_entry, make_profile, parse_status, status_name)
from lexer import ProtocolError, parse_choice, parse_int, require


class OperationEngine:
    """Applies mutating commands and renders query results."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def execute(self, command, args):
        handlers = {
            "PROFILE": self.profile, "ADD": self.add, "READ": self.read,
            "STATUS": self.status, "REMOVE": self.remove,
            "REPORT": self.report, "ROLLBACK": self.rollback,
        }
        handler = handlers.get(command)
        if handler is None:
            raise ProtocolError("SYNTAX")
        return handler(args)

    def _profile(self, user):
        profile = self.repository.get_profile(user)
        if profile is None:
            raise ProtocolError("NOT_FOUND")
        return profile

    def _entry(self, user, book):
        entry = self.repository.get_entry(user, book)
        if entry is None:
            raise ProtocolError("NOT_FOUND")
        return entry

    def profile(self, args):
        user = require(args, "user")
        name = require(args, "name")
        goal = parse_int(require(args, "goal"), 1, 1_000_000)
        old = self.repository.get_profile(user)
        try:
            built = make_profile(user, name, goal)
        except ValueError:
            raise ProtocolError("RANGE")
        self.journal.record_profile(user, old)
        self.repository.put_profile(built)
        created = 1 if old is None else 0
        return f"OK PROFILE user={user} name={name} goal={goal} created={created}"

    def add(self, args):
        user = require(args, "user")
        book = require(args, "book")
        title = require(args, "title")
        total = parse_int(require(args, "pages"), 1, 1_000_000)
        status = parse_status(args.get("state", "want"))
        self._profile(user)
        if self.repository.get_entry(user, book) is not None:
            raise ProtocolError("EXISTS")
        pages = total if status == STATUS_READ else 0
        try:
            built = make_entry(user, book, title, total, pages, status)
        except ValueError:
            raise ProtocolError("RANGE")
        self.journal.record_entry("add", None, built)
        self.repository.put_entry(built)
        return (f"OK ADD user={user} book={book} state={status_name(status)} "
                f"progress={pages}/{total}")

    def read(self, args):
        user = require(args, "user")
        book = require(args, "book")
        delta = parse_int(require(args, "delta"), 1, 1_000_000)
        entry = self._entry(user, book)
        if entry.status == STATUS_READ:
            raise ProtocolError("STATE")
        pages = entry.pages + delta
        if pages > entry.total:
            raise ProtocolError("RANGE")
        status = STATUS_READ if pages == entry.total else STATUS_READING
        built = replace(entry, pages=pages, status=status)
        self.journal.record_entry("entry", entry, built)
        self.repository.put_entry(built)
        finished = 1 if status == STATUS_READ else 0
        return (f"OK READ user={user} book={book} state={status_name(status)} "
                f"progress={pages}/{entry.total} finished={finished}")

    def status(self, args):
        user = require(args, "user")
        book = require(args, "book")
        target = parse_status(require(args, "state"))
        entry = self._entry(user, book)
        if target == entry.status:
            return (f"OK STATUS user={user} book={book} state={status_name(entry.status)} "
                    f"progress={entry.pages}/{entry.total}")
        if target == STATUS_READ:
            pages = entry.total
        elif entry.status == STATUS_READ:
            raise ProtocolError("STATE")
        elif target == STATUS_WANT:
            if entry.pages != 0:
                raise ProtocolError("STATE")
            pages = 0
        else:
            pages = entry.pages
        built = replace(entry, pages=pages, status=target)
        self.journal.record_entry("entry", entry, built)
        self.repository.put_entry(built)
        return (f"OK STATUS user={user} book={book} state={status_name(target)} "
                f"progress={pages}/{entry.total}")

    def remove(self, args):
        user = require(args, "user")
        book = require(args, "book")
        entry = self._entry(user, book)
        self.journal.record_entry("remove", entry, None)
        self.repository.remove_entry(user, book)
        return f"OK REMOVE user={user} book={book}"

    def report(self, args):
        scope = args.get("scope", "user")
        if scope == "user":
            user = require(args, "user")
            self._profile(user)
            return metrics.render_user(user, metrics.user_stats(self.repository, user))
        if scope == "filter":
            return self._report_filter(args)
        if scope == "leaderboard":
            top = parse_int(args.get("top", "5"), 1, 20)
            rows = search.leaderboard(self.repository, top)
            lines = [f"OK LEADERBOARD count={len(rows)}"]
            for rank, (profile, stats) in enumerate(rows, 1):
                lines.append(metrics.render_rank(rank, profile, stats))
            return "\n".join(lines)
        raise ProtocolError("ARG")

    def _report_filter(self, args):
        user = require(args, "user")
        self._profile(user)
        state = parse_status(args["state"]) if "state" in args else None
        minimum = parse_int(args.get("min", "0"), 0, 1_000_000)
        sort_key = parse_choice(args.get("sort", "book"), {"book", "title", "progress"})
        order = parse_choice(args.get("order", "asc"), {"asc", "desc"})
        rows = search.filter_entries(self.repository, user, state, minimum,
                                      sort_key, order == "desc")
        lines = [f"OK FILTER user={user} count={len(rows)}"]
        for entry in rows:
            lines.append(metrics.render_row(entry))
        return "\n".join(lines)

    def rollback(self, args):
        steps = parse_int(require(args, "steps"), 1, 1000)
        undone = 0
        while undone < steps and self.journal.undo(self.repository):
            undone += 1
        return f"OK ROLLBACK undone={undone} remaining={len(self.journal.records)}"
