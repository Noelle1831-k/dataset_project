import domain
import metrics
from lexer import parse_lang, parse_uint, reject_extra


def fail(code):
    return False, [f"ERR {code}"]


class SearchEngine:
    def __init__(self, registry):
        self.registry = registry

    def filter_jobs(self, args):
        code = reject_extra(args, {"lang", "status", "min", "max", "sort", "order", "limit"})
        if code:
            return fail("ARG")
        lang = None
        if "lang" in args:
            lang = parse_lang(args["lang"])
            if lang is None:
                return fail("ARG")
        status = args.get("status")
        if status is not None and status not in domain.STATUSES:
            return fail("ARG")
        low = parse_uint(args.get("min", "0"), 10000)
        high = parse_uint(args.get("max", "10000"), 10000)
        if low is None or high is None or low > high:
            return fail("ARG")
        sort_key = args.get("sort", "id")
        if sort_key not in ("id", "quality", "progress", "chars", "score"):
            return fail("ARG")
        order = args.get("order", "asc")
        if order not in ("asc", "desc"):
            return fail("ARG")
        limit = parse_uint(args.get("limit", "100"), 100)
        if limit is None:
            return fail("ARG")
        selected = []
        for job in self.registry.values():
            if lang is not None and job.lang != lang:
                continue
            if status is not None and job.status != status:
                continue
            if job.quality < low or job.quality > high:
                continue
            selected.append(job)
        if sort_key == "id":
            selected.sort(key=lambda job: job.id, reverse=(order == "desc"))
        else:
            def sort_value(job):
                if sort_key == "quality":
                    return job.quality
                if sort_key == "progress":
                    return job.translated
                if sort_key == "chars":
                    return job.chars
                return domain.score_of(job)

            if order == "desc":
                selected.sort(key=lambda job: (-sort_value(job), job.id))
            else:
                selected.sort(key=lambda job: (sort_value(job), job.id))
        matched = len(selected)
        shown = selected[:limit]
        lines = [metrics.format_job(job) for job in shown]
        lines.append(f"COUNT matched={matched} shown={len(shown)}")
        return True, lines
