"""Stateful domain operations, policy checks and command result lines."""

import metrics
import search
from domain import (
    FIELDS,
    ROLES,
    build_member,
    member_line,
    normalize_class,
    read_field,
    with_stat,
)
from lexer import decode_int, parse_pairs

STAT_LOW = 0
STAT_HIGH = 100
STEP_LIMIT = 64

REGISTER_KEYS = {"id", "class", "atk", "def", "sup"}
UPDATE_KEYS = {"id", "field", "value"}
REMOVE_KEYS = {"id"}
ROLLBACK_KEYS = {"steps"}
PARTY_KEYS = {"size", "min_atk", "min_sup"}
FILTER_KEYS = {"class", "role", "min_atk", "max_atk"}


class OperationEngine:
    """Routes decoded commands over a registry plus its undo journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def execute(self, command, tokens):
        """Return (output lines, stop_flag) for one decoded command."""
        if command == "REGISTER":
            return self.do_register(tokens), False
        if command == "UPDATE":
            return self.do_update(tokens), False
        if command == "REMOVE":
            return self.do_remove(tokens), False
        if command == "ROLLBACK":
            return self.do_rollback(tokens), False
        if command == "PARTY":
            return self.do_party(tokens), False
        if command == "FILTER":
            return self.do_filter(tokens), False
        if command == "REPORT":
            return self.do_report(tokens), False
        if command in ("EXIT", "QUIT"):
            return ["BYE"], True
        return ["ERR UNKNOWN_COMMAND"], False

    def do_register(self, tokens):
        """Create a member after full field validation."""
        pairs, error = parse_pairs(tokens, REGISTER_KEYS)
        if error is not None:
            return ["ERR " + error]
        if set(pairs) != REGISTER_KEYS:
            return ["ERR BAD_ARG"]
        atk = decode_int(pairs["atk"], STAT_LOW, STAT_HIGH)
        guard = decode_int(pairs["def"], STAT_LOW, STAT_HIGH)
        sup = decode_int(pairs["sup"], STAT_LOW, STAT_HIGH)
        member, error = build_member(pairs["id"], pairs["class"], atk, guard, sup)
        if error is not None:
            return ["ERR " + error]
        error = self.registry.add(member)
        if error is not None:
            return ["ERR " + error]
        self.journal.record("REGISTER", None, member)
        return ["OK REGISTER id={} total={}".format(member.ident, member.total)]

    def do_update(self, tokens):
        """Replace one field of an existing member and journal the old value."""
        pairs, error = parse_pairs(tokens, UPDATE_KEYS)
        if error is not None:
            return ["ERR " + error]
        if set(pairs) != UPDATE_KEYS:
            return ["ERR BAD_ARG"]
        field = pairs["field"].lower()
        if field not in FIELDS:
            return ["ERR BAD_ARG"]
        member = self.registry.get(pairs["id"])
        if member is None:
            return ["ERR NOT_FOUND"]
        if field == "class":
            value = normalize_class(pairs["value"])
            if value is None:
                return ["ERR BAD_VALUE"]
        else:
            value = decode_int(pairs["value"], STAT_LOW, STAT_HIGH)
            if value is None:
                return ["ERR BAD_ARG"]
        updated = with_stat(member, field, value)
        if read_field(updated, field) == read_field(member, field):
            return ["OK UPDATE id={} field={} value={}".format(member.ident, field, value)]
        self.registry.replace(updated)
        self.journal.record("UPDATE", member, updated)
        return ["OK UPDATE id={} field={} value={}".format(updated.ident, field, value)]

    def do_remove(self, tokens):
        """Delete a member and keep its snapshot for rollback."""
        pairs, error = parse_pairs(tokens, REMOVE_KEYS)
        if error is not None:
            return ["ERR " + error]
        if set(pairs) != REMOVE_KEYS:
            return ["ERR BAD_ARG"]
        member = self.registry.remove(pairs["id"])
        if member is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("REMOVE", member, None)
        return ["OK REMOVE id={} total={}".format(member.ident, self.registry.size())]

    def do_rollback(self, tokens):
        """Replay inverse operations newest-first."""
        pairs, error = parse_pairs(tokens, ROLLBACK_KEYS)
        if error is not None:
            return ["ERR " + error]
        steps = 1
        if "steps" in pairs:
            steps = decode_int(pairs["steps"], 1, STEP_LIMIT)
            if steps is None:
                return ["ERR BAD_ARG"]
        if self.journal.is_empty():
            return ["ERR JOURNAL_EMPTY"]
        done, last = self.journal.undo(self.registry, steps)
        return ["ROLLBACK undone={} depth={} last={}".format(done, self.journal.depth(), last)]

    def do_party(self, tokens):
        """Select the highest-scoring eligible combination of the given size."""
        pairs, error = parse_pairs(tokens, PARTY_KEYS)
        if error is not None:
            return ["ERR " + error]
        if "size" not in pairs:
            return ["ERR BAD_ARG"]
        size = decode_int(pairs["size"], search.PARTY_MIN_SIZE, search.PARTY_MAX_SIZE)
        if size is None:
            return ["ERR BAD_ARG"]
        min_atk = None
        if "min_atk" in pairs:
            min_atk = decode_int(pairs["min_atk"], STAT_LOW, STAT_HIGH)
            if min_atk is None:
                return ["ERR BAD_ARG"]
        min_sup = None
        if "min_sup" in pairs:
            min_sup = decode_int(pairs["min_sup"], STAT_LOW, STAT_HIGH)
            if min_sup is None:
                return ["ERR BAD_ARG"]
        candidates = search.filter_members(self.registry.members(), None, None, min_atk, None)
        if min_sup is not None:
            candidates = [m for m in candidates if m.sup >= min_sup]
        ids, score, error = search.best_party(candidates, size)
        if error is not None:
            return ["ERR " + error]
        return ["OK PARTY size={} score={} ids={}".format(size, score, ",".join(ids))]

    def do_filter(self, tokens):
        """Render an id-sorted roster slice for optional predicates."""
        pairs, error = parse_pairs(tokens, FILTER_KEYS)
        if error is not None:
            return ["ERR " + error]
        klass = None
        if "class" in pairs:
            klass = normalize_class(pairs["class"])
            if klass is None:
                return ["ERR BAD_VALUE"]
        role = None
        if "role" in pairs:
            role = pairs["role"].lower()
            if role not in ROLES:
                return ["ERR BAD_VALUE"]
        low = None
        high = None
        if "min_atk" in pairs:
            low = decode_int(pairs["min_atk"], STAT_LOW, STAT_HIGH)
            if low is None:
                return ["ERR BAD_ARG"]
        if "max_atk" in pairs:
            high = decode_int(pairs["max_atk"], STAT_LOW, STAT_HIGH)
            if high is None:
                return ["ERR BAD_ARG"]
        if low is not None and high is not None and low > high:
            return ["ERR BAD_ARG"]
        selected = search.filter_members(self.registry.members(), klass, role, low, high)
        lines = ["FILTER count={}".format(len(selected))]
        for member in selected:
            lines.append(member_line(member))
        return lines

    def do_report(self, tokens):
        """Emit the single aggregate roster report."""
        if tokens:
            return ["ERR BAD_ARG"]
        return [metrics.report_line(self.registry)]
