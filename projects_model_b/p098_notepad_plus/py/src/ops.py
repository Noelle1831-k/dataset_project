"""Stateful document operations and lifecycle policy."""
from typing import Dict, List, Optional, Tuple
from domain import Document, build_document
import lexer
from journal import JournalLog
from registry import Registry

Result = Tuple[bool, List[str], Optional[str]]


def _ok(lines: List[str]) -> Result:
    return True, lines, None


def _err(code: str) -> Result:
    return False, [], code


class OperationEngine:
    """Coordinates validation, repository writes, and journal snapshots."""

    def __init__(self, registry: Registry, journal: JournalLog) -> None:
        self.registry = registry
        self.journal = journal

    def create(self, fields: Dict[str, str]) -> Result:
        allowed = {"id", "title", "theme", "text", "status"}
        if not lexer.clean_keys(fields, allowed):
            return _err("ARG")
        if not lexer.require_fields(fields, ("id", "title", "theme")):
            return _err("ARG")
        doc_id = fields["id"]
        title = fields["title"]
        theme = fields["theme"]
        raw_text = fields.get("text", "")
        status = fields.get("status", "active")
        if not lexer.id_ok(doc_id) or not lexer.title_ok(title):
            return _err("ARG")
        if not lexer.theme_ok(theme) or not lexer.status_ok(status):
            return _err("DOMAIN")
        if not lexer.text_token_ok(raw_text):
            return _err("RANGE")
        if self.registry.get(doc_id) is not None:
            return _err("EXISTS")
        doc = build_document(doc_id, title, theme, status, lexer.decode_text(raw_text))
        self.registry.add(doc)
        line = "OK CREATE id=%s rev=%d chars=%d words=%d" % (
            doc.doc_id, doc.revision, doc.chars(), doc.words())
        return _ok([line])

    def edit(self, fields: Dict[str, str]) -> Result:
        allowed = {"id", "mode", "text", "pos", "find", "with", "count"}
        if not lexer.clean_keys(fields, allowed):
            return _err("ARG")
        if not lexer.require_fields(fields, ("id", "mode")):
            return _err("ARG")
        doc = self.registry.get(fields["id"])
        if doc is None:
            return _err("NOT_FOUND")
        mode = fields["mode"]
        if mode not in ("append", "prepend", "insert", "replace", "delete",
                        "archive", "unarchive"):
            return _err("ARG")
        if doc.status == "archived" and mode != "unarchive":
            return _err("ARCHIVED")
        new_text = doc.text
        new_status = doc.status
        if mode in ("append", "prepend", "insert"):
            if not lexer.require_fields(fields, ("text",)):
                return _err("ARG")
            raw = fields["text"]
            if not lexer.text_token_ok(raw):
                return _err("RANGE")
            piece = lexer.decode_text(raw)
            if not piece:
                return _err("ARG")
            if mode == "append":
                new_text = doc.text + piece
            elif mode == "prepend":
                new_text = piece + doc.text
            else:
                pos = lexer.parse_int(fields.get("pos"), 0, len(doc.text))
                if pos is None:
                    return _err("ARG")
                new_text = doc.text[:pos] + piece + doc.text[pos:]
        elif mode == "replace":
            if not lexer.require_fields(fields, ("find",)) or "with" not in fields:
                return _err("ARG")
            find = lexer.decode_text(fields["find"])
            replacement = lexer.decode_text(fields["with"])
            if not find or not lexer.text_token_ok(fields["find"]) or not lexer.text_token_ok(fields["with"]):
                return _err("ARG")
            at = doc.text.find(find)
            if at < 0:
                return _err("NO_MATCH")
            new_text = doc.text[:at] + replacement + doc.text[at + len(find):]
        elif mode == "delete":
            count = lexer.parse_int(fields.get("count"), 1, len(doc.text))
            if count is None:
                return _err("RANGE")
            new_text = doc.text[:len(doc.text) - count]
        elif mode == "archive":
            if doc.status == "archived":
                return _err("ARCHIVED")
            new_status = "archived"
        else:
            if doc.status == "active":
                return _err("ARG")
            new_status = "active"
        if len(new_text) > lexer.MAX_TEXT:
            return _err("RANGE")
        self.journal.record(doc, mode)
        doc.text = new_text
        doc.status = new_status
        doc.revision += 1
        line = "OK EDIT id=%s mode=%s rev=%d chars=%d words=%d score=%d" % (
            doc.doc_id, mode, doc.revision, doc.chars(), doc.words(), doc.score())
        return _ok([line])

    def undo(self, fields: Dict[str, str]) -> Result:
        if not lexer.clean_keys(fields, {"id", "steps"}):
            return _err("ARG")
        if not lexer.require_fields(fields, ("id",)):
            return _err("ARG")
        steps = lexer.parse_int(fields.get("steps", "1"), 1, 20)
        if steps is None:
            return _err("ARG")
        doc = self.registry.get(fields["id"])
        if doc is None:
            return _err("NOT_FOUND")
        replayed = self.journal.undo(doc, steps)
        if replayed == 0:
            return _err("EMPTY")
        line = "OK UNDO id=%s rev=%d chars=%d words=%d score=%d" % (
            doc.doc_id, doc.revision, doc.chars(), doc.words(), doc.score())
        return _ok([line])

    def remove(self, fields: Dict[str, str]) -> Result:
        if not lexer.clean_keys(fields, {"id"}):
            return _err("ARG")
        if not lexer.require_fields(fields, ("id",)):
            return _err("ARG")
        doc_id = fields["id"]
        if not self.registry.remove(doc_id):
            return _err("NOT_FOUND")
        self.journal.discard(doc_id)
        return _ok(["OK REMOVE id=%s" % doc_id])
