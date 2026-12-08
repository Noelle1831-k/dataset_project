"""Stateful palette commands, validation policy, and journal commits."""
from typing import List, Optional

from domain import build_color
from journal import JournalLog
from lexer import decode_hex, decode_id, decode_int, decode_role
from registry import Repository


class OperationEngine:
    """Apply mutations atomically after grammar and domain validation."""

    def __init__(self, repo: Repository, journal: JournalLog) -> None:
        self.repo = repo
        self.journal = journal

    def _remember(self, label: str) -> None:
        self.journal.record(label, self.repo.snapshot())

    def _decode_define(self, args: List[str]):
        if len(args) != 3:
            return None, "ERR ARITY"
        ident = decode_id(args[0])
        if ident is None:
            return None, "ERR BAD_ID"
        hex_code = decode_hex(args[1])
        if hex_code is None:
            return None, "ERR BAD_HEX"
        role = decode_role(args[2])
        if role is None:
            return None, "ERR BAD_ROLE"
        return (ident, hex_code, role), None

    def _decode_update(self, args: List[str]):
        if len(args) not in (2, 3):
            return None, "ERR ARITY"
        ident = decode_id(args[0])
        if ident is None:
            return None, "ERR BAD_ID"
        hex_code = decode_hex(args[1])
        if hex_code is None:
            return None, "ERR BAD_HEX"
        role: Optional[str] = None
        if len(args) == 3:
            role = decode_role(args[2])
            if role is None:
                return None, "ERR BAD_ROLE"
        return (ident, hex_code, role), None

    def define(self, args: List[str]) -> List[str]:
        """Create a color and reject duplicate identifiers."""
        parsed, error = self._decode_define(args)
        if error:
            return [error]
        ident, hex_code, role = parsed
        if self.repo.has(ident):
            return ["ERR DUP_ID"]
        self._remember("DEFINE")
        self.repo.add(build_color(ident, hex_code, role))
        return [f"OK DEFINED {ident}"]

    def update(self, args: List[str]) -> List[str]:
        """Replace hex and optionally role for an existing identifier."""
        parsed, error = self._decode_update(args)
        if error:
            return [error]
        ident, hex_code, role = parsed
        if not self.repo.has(ident):
            return ["ERR NOT_FOUND"]
        if role is None:
            role = self.repo.get(ident).role
        self._remember("UPDATE")
        self.repo.replace(build_color(ident, hex_code, role))
        return [f"OK UPDATED {ident}"]

    def remove(self, args: List[str]) -> List[str]:
        """Delete an existing entry while preserving a reversible snapshot."""
        if len(args) != 1:
            return ["ERR ARITY"]
        ident = decode_id(args[0])
        if ident is None:
            return ["ERR BAD_ID"]
        if not self.repo.has(ident):
            return ["ERR NOT_FOUND"]
        self._remember("REMOVE")
        self.repo.remove(ident)
        return [f"OK REMOVED {ident}"]

    def rollback(self, args: List[str]) -> List[str]:
        """Undo one or more committed mutations, capped by journal depth."""
        if len(args) != 1:
            return ["ERR ARITY"]
        steps = decode_int(args[0], 1, 1_000_000)
        if steps is None:
            return ["ERR BAD_ARG"]
        if self.journal.available() == 0:
            return ["ERR EMPTY"]
        actual = self.journal.rewind(steps, self.repo)
        return [f"OK ROLLBACK {actual}"]
