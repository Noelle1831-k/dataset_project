"""Journaled state transitions and conversion operations."""
from domain import DomainError, convert_value, make_record, update_record
from lexer import decode_int, decode_name, decode_quantity, parse_pairs, require_keys


class OperationEngine:
    """Applies validated mutations and conversion policy."""

    FIELDS = {"id", "category", "from", "to", "factor", "offset"}
    UPDATE_FIELDS = {"id", "factor", "offset"}

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def define(self, tokens):
        """Register one conversion rule after full validation."""
        pairs = parse_pairs(tokens, self.FIELDS)
        require_keys(pairs, ("id", "category", "from", "to", "factor", "offset"))
        names = {key: decode_name(pairs[key]) for key in ("id", "category", "from", "to")}
        factor = decode_int(pairs["factor"])
        offset = decode_int(pairs["offset"])
        if self.repository.get(names["id"]) is not None:
            raise DomainError("DUPLICATE")
        record = make_record({"factor": factor, "offset": offset}, names)
        self.journal.capture(self.repository, "DEFINE")
        self.repository.add(record)
        return ["OK DEFINED id=" + names["id"]]

    def update(self, tokens):
        """Update numeric fields, or fail without touching the journal."""
        pairs = parse_pairs(tokens, self.UPDATE_FIELDS)
        require_keys(pairs, ("id",), ("factor", "offset"))
        ident = decode_name(pairs["id"])
        factor = decode_int(pairs["factor"]) if "factor" in pairs else None
        offset = decode_int(pairs["offset"]) if "offset" in pairs else None
        record = self.repository.get(ident)
        if record is None:
            raise DomainError("NOT_FOUND")
        candidate = record.copy()
        try:
            update_record(candidate, factor, offset)
        except DomainError:
            raise
        self.journal.capture(self.repository, "UPDATE")
        update_record(record, factor, offset)
        return ["OK UPDATED id=%s factor=%d offset=%d" %
                (ident, record.factor, record.offset)]

    def remove(self, tokens):
        """Delete one registered rule."""
        pairs = parse_pairs(tokens, {"id"})
        require_keys(pairs, ("id",))
        ident = decode_name(pairs["id"])
        if self.repository.get(ident) is None:
            raise DomainError("NOT_FOUND")
        self.journal.capture(self.repository, "REMOVE")
        self.repository.remove(ident)
        return ["OK REMOVED id=" + ident]

    def convert(self, tokens):
        """Convert one scaled integer and count the successful use."""
        pairs = parse_pairs(tokens, {"id", "value"})
        require_keys(pairs, ("id", "value"))
        ident = decode_name(pairs["id"])
        value = decode_quantity(pairs["value"])
        record = self.repository.get(ident)
        if record is None:
            raise DomainError("NOT_FOUND")
        result = convert_value(record, value)
        self.journal.capture(self.repository, "CONVERT")
        record.uses += 1
        return ["RESULT id=%s value=%d out=%d from=%s to=%s" %
                (ident, value, result, record.source, record.target)]
