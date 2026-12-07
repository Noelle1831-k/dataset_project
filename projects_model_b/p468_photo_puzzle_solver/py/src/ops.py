"""State-changing puzzle operations and policy checks."""
from domain import make_piece
from journal import Journal
from lexer import decode_category, decode_id, parse_int
from registry import Registry


class OperationEngine:
    """Applies register/place/rotate/hint/rollback mutations."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()

    def handle(self, command, fields):
        """Return output lines for a mutation, or None for another route."""
        if command == "REGISTER":
            return self._register(fields)
        if command == "PLACE":
            return self._place(fields)
        if command == "ROTATE":
            return self._rotate(fields)
        if command == "HINT":
            return self._hint(fields)
        if command == "ROLLBACK":
            return self._rollback(fields)
        return None

    def _register(self, fields):
        if set(fields) != {"id", "slot", "rot", "cat"}:
            return ["ERR SYNTAX"]
        pid, perr = decode_id(fields)
        cat, cerr = decode_category(fields)
        slot = parse_int(fields.get("slot"), 1, 999)
        rot = parse_int(fields.get("rot"), 0, 3)
        if perr or cerr or slot is None or rot is None:
            return ["ERR ARG"]
        if self.registry.find(pid) is not None:
            return ["ERR DUP"]
        self.journal.record(self.registry)
        self.registry.add(make_piece(pid, cat, slot, rot))
        return [f"OK REGISTER id={pid} pieces={self.registry.size()}"]

    def _place(self, fields):
        if set(fields) != {"id", "slot", "rot"}:
            return ["ERR SYNTAX"]
        pid, perr = decode_id(fields)
        slot = parse_int(fields.get("slot"), 1, 999)
        rot = parse_int(fields.get("rot"), 0, 3)
        if perr or slot is None or rot is None:
            return ["ERR ARG"]
        piece = self.registry.find(pid)
        if piece is None:
            return ["ERR NOT_FOUND"]
        other = self.registry.occupant(slot)
        if other is not None and other.id != pid:
            return ["ERR OCCUPIED"]
        self.journal.record(self.registry)
        self.registry.place(piece, slot, rot)
        return [f"OK PLACE id={pid} slot={slot} rot={rot} state={piece.state()} fit={piece.fit()}"]

    def _rotate(self, fields):
        if set(fields) != {"id", "by"}:
            return ["ERR SYNTAX"]
        pid, perr = decode_id(fields)
        turns = parse_int(fields.get("by"), 1, 3)
        if perr or turns is None:
            return ["ERR ARG"]
        piece = self.registry.find(pid)
        if piece is None:
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry)
        piece.rot = (piece.rot + turns) % 4
        piece.turns += 1
        return [f"OK ROTATE id={pid} rot={piece.rot} turns={piece.turns} fit={piece.fit()}"]

    def _hint(self, fields):
        if set(fields) != {"id"}:
            return ["ERR SYNTAX"]
        pid, perr = decode_id(fields)
        if perr:
            return ["ERR ARG"]
        piece = self.registry.find(pid)
        if piece is None:
            return ["ERR NOT_FOUND"]
        if piece.state() == "solved":
            return ["ERR SOLVED"]
        self.journal.record(self.registry)
        piece.hints += 1
        return [f"OK HINT id={pid} slot={piece.target_slot} rot={piece.target_rot} hints={piece.hints}"]

    def _rollback(self, fields):
        if set(fields) != {"n"}:
            return ["ERR SYNTAX"]
        count = parse_int(fields.get("n"), 1, 100)
        if count is None:
            return ["ERR ARG"]
        if not self.journal.can_rollback(count):
            return ["ERR RANGE"]
        depth = self.journal.rollback(self.registry, count)
        return [f"OK ROLLBACK n={count} depth={depth} pieces={self.registry.size()}"]
