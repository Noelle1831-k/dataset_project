"""Stateful audit operations with policy validation and alert classification."""

import domain
import lexer


class OperationEngine:
    """Coordinate mutations while preserving undo checkpoints."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _checkpoint(self):
        """Capture the state before a mutation and return its label."""
        return self.journal.capture(self.registry.capture())

    def register(self, tokens):
        """Create a pending source-file entity."""
        if len(tokens) != 5:
            return ["ERR ARG_COUNT"]
        file_id, error = lexer.decode_id(tokens[1])
        if error:
            return ["ERR " + error]
        path, error = lexer.decode_path(tokens[2])
        if error:
            return ["ERR " + error]
        lang, error = lexer.decode_lang(tokens[3])
        if error:
            return ["ERR " + error]
        lines, error = lexer.decode_int(tokens[4], 1, 1_000_000)
        if error:
            return ["ERR " + error]
        if self.registry.get(file_id) is not None:
            return ["ERR DUPLICATE"]
        self._checkpoint()
        record = domain.make_record(file_id, path, lang, lines)
        self.registry.add(record)
        return [f"OK REGISTER id={file_id} path={path} lang={lang} lines={lines}"]

    def audit(self, tokens):
        """Store metric counts and recalculate the file's style score."""
        if len(tokens) != 6:
            return ["ERR ARG_COUNT"]
        file_id, error = lexer.decode_id(tokens[1])
        if error:
            return ["ERR " + error]
        record = self.registry.get(file_id)
        if record is None:
            return ["ERR NOT_FOUND"]
        counts = []
        for token in tokens[2:]:
            value, error = lexer.decode_int(token, 0, 1_000_000)
            if error:
                return ["ERR " + error]
            counts.append(value)
        self._checkpoint()
        domain.apply_audit(record, tuple(counts))
        return [
            f"OK AUDIT id={file_id} score={record.score} grade={record.grade} status={record.status}"
        ]

    def remove(self, tokens):
        """Delete an entity while leaving a restorable checkpoint."""
        if len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        file_id, error = lexer.decode_id(tokens[1])
        if error:
            return ["ERR " + error]
        if self.registry.get(file_id) is None:
            return ["ERR NOT_FOUND"]
        self._checkpoint()
        self.registry.remove(file_id)
        return [f"OK REMOVE id={file_id}"]

    def rollback(self, tokens):
        """Restore a journal image, making the rollback itself undoable."""
        if len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        snapshot = tokens[1]
        state = self.journal.restore(snapshot)
        if state is None:
            return ["ERR SNAPSHOT"]
        self._checkpoint()
        self.registry.restore(state)
        return [f"OK ROLLBACK snapshot={snapshot} files={self.registry.count()}"]
