"""Stateful clip-library and stitch-plan operations."""
from domain import Clip, MODES, FIELD_LIMITS, assemble_project
from lexer import bounded, csv_ids, is_identifier
import metrics

FIELDS = tuple(FIELD_LIMITS)
class OperationEngine:
    """Applies validated mutations and read-only inspections."""
    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal
    def register(self, args):
        if not args.only(set(FIELDS) | {"id"}) or not args.has("id"):
            return "ERR SYNTAX"
        if any(not args.has(field) for field in FIELDS):
            return "ERR SYNTAX"
        cid = args.get("id")
        if not is_identifier(cid):
            return "ERR ARG"
        values = {}
        for field in FIELDS:
            value = bounded(args.get(field), *FIELD_LIMITS[field])
            if value is None:
                return "ERR ARG"
            values[field] = value
        if self.repo.get_clip(cid) is not None:
            return "ERR EXISTS"
        self.journal.capture(self.repo, "REGISTER")
        self.repo.add_clip(Clip(cid, **values))
        return "OK REGISTER id=%s clips=%d" % (cid, len(self.repo.clips))
    def update(self, args):
        if not args.only(set(FIELDS) | {"id"}) or not args.has("id"):
            return "ERR SYNTAX"
        cid = args.get("id")
        if not is_identifier(cid):
            return "ERR ARG"
        clip = self.repo.get_clip(cid)
        if clip is None:
            return "ERR NOT_FOUND"
        supplied = [field for field in FIELDS if args.has(field)]
        if not supplied:
            return "ERR SYNTAX"
        values = {}
        for field in supplied:
            value = bounded(args.get(field), *FIELD_LIMITS[field])
            if value is None:
                return "ERR ARG"
            values[field] = value
        affected = self.repo.projects_using(cid)
        self.journal.capture(self.repo, "UPDATE")
        data = {field: getattr(clip, field) for field in FIELDS}
        data.update(values)
        self.repo.add_clip(Clip(cid, **data))
        self.repo.rebuild(affected)
        return "OK UPDATE id=%s projects=%d" % (cid, len(affected))
    def remove(self, args):
        if not args.only({"id"}) or not args.has("id"):
            return "ERR SYNTAX"
        cid = args.get("id")
        if not is_identifier(cid):
            return "ERR ARG"
        if self.repo.get_clip(cid) is None:
            return "ERR NOT_FOUND"
        if self.repo.projects_using(cid):
            return "ERR IN_USE"
        self.journal.capture(self.repo, "REMOVE")
        self.repo.remove_clip(cid)
        return "OK REMOVE id=%s clips=%d" % (cid, len(self.repo.clips))
    def stitch(self, args):
        allowed = {"project", "clips", "mode", "overlap"}
        if not args.only(allowed) or any(not args.has(key) for key in allowed):
            return "ERR SYNTAX"
        pid = args.get("project")
        mode = args.get("mode")
        if not is_identifier(pid) or mode not in MODES:
            return "ERR ARG"
        overlap = bounded(args.get("overlap"), 0, 2000)
        if overlap is None or (mode == "cut" and overlap != 0):
            return "ERR ARG"
        ids = csv_ids(args.get("clips"))
        if ids is None or len(ids) < 2:
            return "ERR ARG"
        if any(self.repo.get_clip(cid) is None for cid in ids):
            return "ERR NOT_FOUND"
        self.journal.capture(self.repo, "STITCH")
        project = assemble_project(pid, ids, mode, overlap, self.repo.clips)
        self.repo.add_project(project)
        return "OK STITCH project=%s clips=%d total=%d smooth=%d mode=%s clamped=%d alerts=%s" % (
            pid, len(ids), project.total, project.smooth, mode, project.clamped, project.alerts)
    def inspect(self, args):
        if not args.data:
            clips, projects = self.repo.counts()
            return "HISTORY mutations=%d clips=%d projects=%d" % (self.journal.size(), clips, projects)
        if not args.only({"clip", "project"}) or (args.has("clip") and args.has("project")):
            return "ERR SYNTAX"
        if args.has("clip"):
            clip = self.repo.get_clip(args.get("clip"))
            return metrics.render_clip(clip) if clip is not None else "ERR NOT_FOUND"
        project = self.repo.get_project(args.get("project"))
        return metrics.render_project(project) if project is not None else "ERR NOT_FOUND"
