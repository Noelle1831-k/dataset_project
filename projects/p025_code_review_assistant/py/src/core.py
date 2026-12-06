"""Stateful engine: entries, mutations, undo stack, queries and rendering."""

from analytics import stats_lines
from models import MAX_TEXT_LEN, HistoryRecord, fmt2
from parser import parse_count, split_head, words
from ranking import rank_lines
from store import clone_entry, make_entry, next_available, touch_entry

RULES = (
    ("R1_long_line", 2, "line length over 60 characters"),
    ("R2_forbidden", 3, "forbidden token for the language"),
    ("R3_duplicate", 1, "token repeated three or more times"),
    ("R4_deep_nest", 2, "brace depth of four or more"),
    ("R5_group_missing", 2, "missing identifier inside a group range"),
    ("R6_naming", 1, "identifier without lowercase letters"),
)

LANG = "py"


class EngineError(Exception):
    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Engine:
    def __init__(self):
        self.entries = {}
        self.history = []
        self.next_hint = 1

    # ---- helpers -------------------------------------------------
    def alloc_id(self):
        cand = next_available(self.entries, self.next_hint)
        self.next_hint = cand + 1
        return cand

    def get(self, raw_id):
        eid = parse_count(raw_id)
        if eid < 1:
            raise EngineError("BAD_ID")
        ent = self.entries.get(eid)
        if ent is None:
            raise EngineError("NO_ENTRY")
        return ent

    def push(self, op, eid, before):
        self.history.append(HistoryRecord(op, eid, before))

    # ---- mutations ----------------------------------------------
    def add(self, text):
        body = text.strip()
        if not body:
            raise EngineError("MISSING_TEXT")
        if len(body) > MAX_TEXT_LEN:
            raise EngineError("TEXT_TOO_LONG")
        eid = self.alloc_id()
        ent = make_entry(eid, body)
        self.entries[eid] = ent
        self.push("ADD", eid, clone_entry(ent))
        return [f"OK {eid}"]

    def update(self, raw_id, text):
        eid = parse_count(raw_id)
        if eid < 1:
            raise EngineError("BAD_ID")
        ent = self.entries.get(eid)
        if ent is None:
            raise EngineError("NO_ENTRY")
        body = text.strip()
        if not body:
            raise EngineError("MISSING_TEXT")
        if len(body) > MAX_TEXT_LEN:
            raise EngineError("TEXT_TOO_LONG")
        snapshot = clone_entry(ent)
        touch_entry(ent, body)
        self.push("UPDATE", eid, snapshot)
        return [f"OK {eid} r{ent.rev}"]

    def delete(self, raw_id):
        eid = parse_count(raw_id)
        if eid < 1:
            raise EngineError("BAD_ID")
        ent = self.entries.get(eid)
        if ent is None:
            raise EngineError("NO_ENTRY")
        snapshot = clone_entry(ent)
        del self.entries[eid]
        if eid < self.next_hint:
            self.next_hint = eid
        self.push("DEL", eid, snapshot)
        return [f"OK {eid}"]

    def undo(self, raw_k):
        k = parse_count(raw_k)
        if k < 1:
            raise EngineError("BAD_COUNT")
        applied = 0
        while applied < k and self.history:
            rec = self.history.pop()
            if rec.op == "ADD":
                self.entries.pop(rec.id, None)
                if rec.id < self.next_hint:
                    self.next_hint = rec.id
            else:
                self.entries[rec.id] = rec.before
            applied += 1
        return [f"UNDO {k} applied={applied} entries={len(self.entries)}"]

    # ---- queries ------------------------------------------------
    def review(self, raw_id):
        ent = self.get(raw_id)
        rep = ent.report
        out = [
            f"REVIEW {ent.id} score={fmt2(rep.millis)} grade={rep.grade} lines={rep.lines} viol={len(rep.violations)}"
        ]
        for v in rep.violations:
            out.append(v.render())
        return out

    def score(self, raw_id):
        ent = self.get(raw_id)
        return [f"SCORE {ent.id} score={fmt2(ent.report.millis)} grade={ent.report.grade} total={ent.report.total}"]

    def top(self, raw_n):
        n = parse_count(raw_n)
        if n < 1:
            raise EngineError("BAD_COUNT")
        if not self.entries:
            raise EngineError("EMPTY")
        return rank_lines(self.entries, n, fmt2)

    def history_of(self, raw_id):
        ent = self.get(raw_id)
        out = [f"HISTORY {ent.id} revs={ent.rev}"]
        for point in ent.history:
            out.append(f"  r{point.rev} chars={point.chars} score={fmt2(point.millis)}")
        return out

    def stats(self):
        result = stats_lines(self.entries)
        if result is None:
            raise EngineError("EMPTY")
        return result


def rules_lines():
    out = [f"RULES {len(RULES)}"]
    for code, sev, desc in RULES:
        out.append(f"  {code} sev={sev} {desc}")
    return out


HELP_LINES = [
    "HELP",
    "  ADD <text...>",
    "  UPDATE <id> <text...>",
    "  DEL <id>",
    "  REVIEW <id>",
    "  SCORE <id>",
    "  RULES",
    "  TOP <n>",
    "  HISTORY <id>",
    "  UNDO <k>",
    "  STATS",
    "  QUIT",
]


def dispatch(engine, line):
    trimmed = line.strip()
    parts = words(trimmed)
    if not parts:
        return []
    cmd = parts[0]
    rest = trimmed[len(cmd):].strip()
    if cmd == "ADD":
        return engine.add(rest)
    if cmd == "UPDATE":
        head = split_head(rest)
        if head is None:
            raise EngineError("SYNTAX")
        if len(head) == 1:
            raise EngineError("MISSING_TEXT")
        return engine.update(head[0], head[1])
    if cmd in ("DEL", "REVIEW", "SCORE", "TOP", "HISTORY", "UNDO"):
        if len(words(rest)) != 1:
            raise EngineError("SYNTAX")
        if cmd == "DEL":
            return engine.delete(rest)
        if cmd == "REVIEW":
            return engine.review(rest)
        if cmd == "SCORE":
            return engine.score(rest)
        if cmd == "TOP":
            return engine.top(rest)
        if cmd == "HISTORY":
            return engine.history_of(rest)
        return engine.undo(rest)
    if cmd in ("RULES", "STATS", "HELP"):
        if rest:
            raise EngineError("SYNTAX")
        if cmd == "RULES":
            return rules_lines()
        if cmd == "STATS":
            return engine.stats()
        return list(HELP_LINES)
    raise EngineError("SYNTAX")
