"""Stateful subtitle-project operations and policy triggers."""
import domain as dom
from lexer import LexError, parse_enum, parse_int, parse_word, require, has_only

CREATE_KEYS = ("id", "video", "src", "dst", "fmt", "cues", "chars")


class OperationEngine:
    """Applies commands to a registry and journals every mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, fields):
        """Register a new translation project and derive its cost."""
        has_only(fields, CREATE_KEYS)
        require(fields, CREATE_KEYS)
        pid = parse_word(fields["id"])
        video = parse_word(fields["video"], 1, 32)
        src = parse_enum(fields["src"], dom.LANGS)
        dst = parse_enum(fields["dst"], dom.LANGS)
        fmt = parse_enum(fields["fmt"], dom.FORMATS)
        if src == dst:
            raise LexError("ARG")
        cues = parse_int(fields["cues"], 1, dom.MAX_CUES)
        chars = parse_int(fields["chars"], 0, dom.MAX_CHARS)
        project = dom.build_project(pid, video, src, dst, fmt, cues, chars)
        if not self.registry.add(project):
            raise LexError("DUP")
        self.journal.record_create(pid)
        return ["OK id=%s cost=%d status=%s" % (pid, project.cost, dom.OPEN)]

    def translate(self, fields):
        """Record translated segments and recompute coverage policy."""
        has_only(fields, ("id", "segs"))
        require(fields, ("id", "segs"))
        pid = parse_word(fields["id"])
        project = self.registry.get(pid)
        if project is None:
            raise LexError("NOTFOUND")
        if project.status == dom.LOCKED:
            raise LexError("STATE")
        segs = parse_int(fields["segs"], 0, project.cues)
        snap = dom.snapshot(project)
        project.segs = segs
        project.coverage = dom.coverage_bps(segs, project.cues)
        project.status = dom.classify(segs, project.cues)
        self.journal.record_mutation(pid, snap)
        line = "OK id=%s status=%s coverage=%d segs=%d" % (
            pid, project.status, project.coverage, segs)
        if project.coverage < dom.LOW_COVERAGE:
            line += " alert=LOW"
        return [line]

    def revise(self, fields):
        """Replace the cue/character footprint and reset translation state."""
        has_only(fields, ("id", "cues", "chars", "fmt"))
        require(fields, ("id", "cues", "chars"))
        pid = parse_word(fields["id"])
        project = self.registry.get(pid)
        if project is None:
            raise LexError("NOTFOUND")
        if project.status == dom.LOCKED:
            raise LexError("STATE")
        cues = parse_int(fields["cues"], 1, dom.MAX_CUES)
        chars = parse_int(fields["chars"], 0, dom.MAX_CHARS)
        fmt = parse_enum(fields["fmt"], dom.FORMATS) if "fmt" in fields else project.fmt
        if not dom.check_footprint(cues, chars):
            raise LexError("RANGE")
        snap = dom.snapshot(project)
        project.cues = cues
        project.chars = chars
        project.fmt = fmt
        project.segs = 0
        project.coverage = 0
        project.status = dom.OPEN
        project.rev += 1
        dom.refresh_cost(project)
        self.journal.record_mutation(pid, snap)
        return ["OK id=%s cost=%d rev=%d status=%s"
                % (pid, project.cost, project.rev, project.status)]

    def lock(self, fields):
        """Freeze a project against further translation or revision."""
        has_only(fields, ("id",))
        require(fields, ("id",))
        pid = parse_word(fields["id"])
        project = self.registry.get(pid)
        if project is None:
            raise LexError("NOTFOUND")
        if project.status != dom.LOCKED:
            snap = dom.snapshot(project)
            project.status = dom.LOCKED
            self.journal.record_mutation(pid, snap)
        return ["OK id=%s status=%s" % (pid, project.status)]

    def rollback(self, fields):
        """Undo the newest n journal entries in strict reverse order."""
        has_only(fields, ("n",))
        require(fields, ("n",))
        n = parse_int(fields["n"], 1, 1000)
        if n > self.journal.size():
            raise LexError("RANGE")
        self.journal.undo(self.registry, n, dom.restore)
        return ["OK rolled=%d size=%d" % (n, self.journal.size())]
