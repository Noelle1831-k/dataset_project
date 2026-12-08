"""Stateful caption operations, policy checks and inverse snapshots."""
from domain import fits, install_cue, make_cue, make_video, remove_cue
from lexer import only, parse_int, require, valid_tag


class OperationEngine:
    """Applies validated commands to a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _failed(self, code):
        return {"ok": False, "error": code}

    def register(self, pairs):
        problem = only(pairs, {"vid", "dur_ms", "lang"}) or require(
            pairs, {"vid", "dur_ms", "lang"}
        )
        if problem:
            return self._failed(problem)
        vid, lang = pairs["vid"], pairs["lang"]
        if not valid_tag(vid) or not valid_tag(lang, 12):
            return self._failed("ARG")
        dur_ms, problem = parse_int(pairs["dur_ms"], 1, 3600000)
        if problem:
            return self._failed(problem)
        video = make_video(vid, dur_ms, lang)
        problem = self.registry.add(video)
        if problem:
            return self._failed(problem)
        self.journal.record({"kind": "reg", "vid": vid})
        return {"ok": True, "line": "OK REGISTER " + vid}

    def caption(self, pairs):
        problem = only(pairs, {"vid", "start_ms", "dur_ms", "text"}) or require(
            pairs, {"vid", "start_ms", "dur_ms", "text"}
        )
        if problem:
            return self._failed(problem)
        video, problem = self.registry.require(pairs["vid"])
        if problem:
            return self._failed(problem)
        start_ms, problem = parse_int(pairs["start_ms"], 0, 3600000)
        if problem:
            return self._failed(problem)
        dur_ms, problem = parse_int(pairs["dur_ms"], 1, 3600000)
        if problem:
            return self._failed(problem)
        if not valid_tag(pairs["text"], 40):
            return self._failed("ARG")
        cue = make_cue(start_ms, dur_ms, pairs["text"])
        if not fits(video, cue):
            return self._failed("RANGE")
        problem = install_cue(video, cue)
        if problem:
            return self._failed(problem)
        self.journal.record({"kind": "cap", "vid": video.vid,
                              "cue": (start_ms, dur_ms, pairs["text"])})
        return {"ok": True, "line": "OK CAPTION %s %d %d" % (
            video.vid, start_ms, cue.end_ms())}

    def revise(self, pairs):
        problem = only(pairs, {"vid", "start_ms", "text"}) or require(
            pairs, {"vid", "start_ms", "text"}
        )
        if problem:
            return self._failed(problem)
        video, problem = self.registry.require(pairs["vid"])
        if problem:
            return self._failed(problem)
        start_ms, problem = parse_int(pairs["start_ms"], 0, 3600000)
        if problem:
            return self._failed(problem)
        if not valid_tag(pairs["text"], 40):
            return self._failed("ARG")
        cue = video.cue_at(start_ms)
        if cue is None:
            return self._failed("NOT_FOUND")
        old = cue.text
        cue.text = pairs["text"]
        self.journal.record({"kind": "rev", "vid": video.vid,
                              "start_ms": start_ms, "old": old})
        return {"ok": True, "line": "OK REVISE %s %d" % (video.vid, start_ms)}

    def remove(self, pairs):
        problem = only(pairs, {"vid", "start_ms"}) or require(
            pairs, {"vid", "start_ms"}
        )
        if problem:
            return self._failed(problem)
        video, problem = self.registry.require(pairs["vid"])
        if problem:
            return self._failed(problem)
        start_ms, problem = parse_int(pairs["start_ms"], 0, 3600000)
        if problem:
            return self._failed(problem)
        cue = remove_cue(video, start_ms)
        if cue is None:
            return self._failed("NOT_FOUND")
        self.journal.record({"kind": "rem", "vid": video.vid,
                              "cue": (cue.start_ms, cue.dur_ms, cue.text)})
        return {"ok": True, "line": "OK REMOVE %s %d" % (video.vid, start_ms)}

    def _inverse(self, entry):
        kind = entry["kind"]
        if kind == "reg":
            self.registry.remove(entry["vid"])
            return None
        video, problem = self.registry.require(entry["vid"])
        if problem:
            return "STATE"
        if kind == "cap":
            start_ms = entry["cue"][0]
            if remove_cue(video, start_ms) is None:
                return "STATE"
        elif kind == "rev":
            cue = video.cue_at(entry["start_ms"])
            if cue is None:
                return "STATE"
            cue.text = entry["old"]
        elif kind == "rem":
            start_ms, dur_ms, text = entry["cue"]
            problem = install_cue(video, make_cue(start_ms, dur_ms, text))
            if problem:
                return "STATE"
        return None

    def rollback(self, pairs):
        problem = only(pairs, {"steps"}) or require(pairs, {"steps"})
        if problem:
            return self._failed(problem)
        steps, problem = parse_int(pairs["steps"], 0, 1000000)
        if problem:
            return self._failed(problem)
        applied, problem = self.journal.rollback(steps, self._inverse)
        if problem:
            return self._failed(problem)
        return {"ok": True, "line": "OK ROLLBACK %d" % applied}

    def report(self, pairs):
        problem = only(pairs, {"vid"}) or require(pairs, {"vid"})
        if problem:
            return self._failed(problem)
        video, problem = self.registry.require(pairs["vid"])
        if problem:
            return self._failed(problem)
        return {"ok": True, "data": video}
