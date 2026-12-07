"""Stateful notebook operations and lifecycle policy enforcement."""
import domain
import lexer


class OperationEngine:
    """Validate requests, journal snapshots, then mutate the registry."""

    REGISTER_KEYS = {"title", "lang", "topic", "score", "status", "tag"}
    UPDATE_KEYS = {"id", "title", "lang", "topic", "score", "status", "tag"}

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a note after validating all fields."""
        if not lexer.check_keys(fields, self.REGISTER_KEYS):
            return {"ok": False, "code": "ARG"}
        title = lexer.text_field(fields, "title")
        topic = lexer.text_field(fields, "topic")
        lang = lexer.text_field(fields, "lang")
        tag = lexer.text_field(fields, "tag", required=False, default="general")
        status = lexer.text_field(fields, "status", required=False,
                                  default="draft")
        score = lexer.int_field(fields, "score", 0, 100)
        for result in (title, topic, lang, tag, status, score):
            if not result["ok"]:
                return result
        if not domain.is_lang(lang["value"]) or not domain.is_status(status["value"]):
            return {"ok": False, "code": "ARG"}
        snapshot = self.registry.snapshot()
        self.journal.record(snapshot)
        note_id = self.registry.allocate_id()
        note = domain.build_note(note_id, {
            "title": title["value"], "lang": lang["value"],
            "topic": topic["value"], "score": str(score["value"]),
            "status": status["value"], "tag": tag["value"],
        })
        self.registry.add(note)
        return {"ok": True, "lines": [f"OK id={note_id}"]}

    def update(self, fields):
        """Apply a validated patch and increment the entity revision."""
        if not lexer.check_keys(fields, self.UPDATE_KEYS):
            return {"ok": False, "code": "ARG"}
        id_result = lexer.int_field(fields, "id", 1, (1 << 53) - 1)
        if not id_result["ok"]:
            return id_result
        note = self.registry.get(id_result["value"])
        if note is None:
            return {"ok": False, "code": "NOT_FOUND"}
        mutable = [key for key in self.UPDATE_KEYS if key != "id" and key in fields]
        if not mutable:
            return {"ok": False, "code": "ARG"}
        title = lexer.text_field(fields, "title", required=False,
                                 default=note.title)
        topic = lexer.text_field(fields, "topic", required=False,
                                 default=note.topic)
        lang = lexer.text_field(fields, "lang", required=False, default=note.lang)
        tag = lexer.text_field(fields, "tag", required=False, default=note.tag)
        status = lexer.text_field(fields, "status", required=False,
                                  default=note.status)
        score = lexer.int_field(fields, "score", 0, 100, required=False,
                                default=note.score)
        for result in (title, topic, lang, tag, status, score):
            if not result["ok"]:
                return result
        if not domain.is_lang(lang["value"]) or not domain.is_status(status["value"]):
            return {"ok": False, "code": "ARG"}
        if not domain.can_transition(note.status, status["value"]):
            return {"ok": False, "code": "STATE"}
        snapshot = self.registry.snapshot()
        self.journal.record(snapshot)
        candidate = domain.clone_note(note)
        candidate.title = title["value"]
        candidate.topic = topic["value"]
        candidate.lang = lang["value"]
        candidate.tag = tag["value"]
        candidate.status = status["value"]
        candidate.score = score["value"]
        candidate.rev += 1
        self.registry.replace(candidate)
        return {"ok": True, "lines": [
            f"OK id={candidate.note_id} rev={candidate.rev}"]}

    def remove(self, fields):
        """Remove a live note and capture its pre-mutation state."""
        if not lexer.check_keys(fields, {"id"}):
            return {"ok": False, "code": "ARG"}
        id_result = lexer.int_field(fields, "id", 1, (1 << 53) - 1)
        if not id_result["ok"]:
            return id_result
        note = self.registry.get(id_result["value"])
        if note is None:
            return {"ok": False, "code": "NOT_FOUND"}
        snapshot = self.registry.snapshot()
        self.journal.record(snapshot)
        self.registry.remove(note.note_id)
        return {"ok": True, "lines": [f"OK removed={note.note_id}"]}

    def rollback(self, fields):
        """Replay the oldest snapshot among the requested undo frames."""
        if not lexer.check_keys(fields, {"steps"}):
            return {"ok": False, "code": "ARG"}
        steps = lexer.int_field(fields, "steps", 1, 64, required=False, default=1)
        if not steps["ok"]:
            return steps
        result = self.journal.rollback(steps["value"], self.registry.restore)
        if not result["ok"]:
            return result
        return {"ok": True, "lines": [
            f"OK rolled={result['steps']} history={result['history']}"]}
