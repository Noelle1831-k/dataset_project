"""Stateful domain operations, policy limits and rollback replay."""
from domain import DomainError, build_track, compute_profile
from lexer import reject_unknown, read_int, read_token, to_pairs, validate_id

MUTABLE_FIELDS = ("tempo", "key", "instr", "harm", "loud")
REGISTER_KEYS = {"id", "tempo", "key", "instr", "harm", "loud"}
UPDATE_KEYS = {"id", "tempo", "key", "instr", "harm", "loud"}
REMOVE_KEYS = {"id"}
ROLLBACK_KEYS = {"steps"}


class OperationEngine:
    """Applies parsed arguments to the registry and records journal entries."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _read_ident(self, pairs, require=True):
        if "id" not in pairs:
            return (False, "")
        value = pairs["id"]
        if not validate_id(value):
            return (False, "")
        return (True, value)

    def register(self, tokens):
        """Create a new track, enforcing uniqueness and capacity."""
        pairs = to_pairs(tokens)
        if pairs is None or not reject_unknown(pairs, REGISTER_KEYS):
            return ["ERR SYNTAX"]
        ok_id, ident = self._read_ident(pairs)
        if not ok_id:
            return ["ERR ARG"]
        tempo = read_int(pairs, "tempo", 200, 3000, True)
        key = read_token(pairs, "key", set("CDEFGAB"), True)
        instr = read_int(pairs, "instr", 0, 10000, True)
        harm = read_int(pairs, "harm", 0, 10000, True)
        loud = read_int(pairs, "loud", 0, 10000, True)
        for field in (tempo, key, instr, harm, loud):
            if not field[0]:
                return ["ERR ARG"]
        try:
            track = build_track(ident, tempo[1], key[1], instr[1], harm[1], loud[1])
        except DomainError as exc:
            return [exc.code]
        status = self.registry.add(track)
        if status == "DUP":
            return ["ERR DUP"]
        if status == "LIMIT":
            return ["ERR LIMIT"]
        self.journal.push("REGISTER", ident, track.copy())
        profile = compute_profile(track)
        return ["OK REGISTER %s %s score=%d" % (ident, profile["descriptor"], profile["score"])]

    def update(self, tokens):
        """Mutate one or more features, recomputing the mood profile."""
        pairs = to_pairs(tokens)
        if pairs is None or not reject_unknown(pairs, UPDATE_KEYS):
            return ["ERR SYNTAX"]
        ok_id, ident = self._read_ident(pairs)
        if not ok_id:
            return ["ERR ARG"]
        present = [field for field in MUTABLE_FIELDS if field in pairs]
        if len(present) == 0:
            return ["ERR ARG"]
        tempo = read_int(pairs, "tempo", 200, 3000, False)
        key = read_token(pairs, "key", set("CDEFGAB"), False)
        instr = read_int(pairs, "instr", 0, 10000, False)
        harm = read_int(pairs, "harm", 0, 10000, False)
        loud = read_int(pairs, "loud", 0, 10000, False)
        for field in (tempo, key, instr, harm, loud):
            if not field[0]:
                return ["ERR ARG"]
        track = self.registry.get(ident)
        if track is None:
            return ["ERR NOT_FOUND"]
        values = (tempo[1] if tempo[0] and "tempo" in pairs else track.tempo,
                  key[1] if "key" in pairs else track.key,
                  instr[1] if "instr" in pairs else track.instr,
                  harm[1] if "harm" in pairs else track.harm,
                  loud[1] if "loud" in pairs else track.loud)
        try:
            fresh = build_track(ident, values[0], values[1], values[2], values[3], values[4])
        except DomainError as exc:
            return [exc.code]
        self.journal.push("UPDATE", ident, track.copy())
        self.registry.put(fresh)
        profile = compute_profile(fresh)
        return ["OK UPDATE %s %s score=%d" % (ident, profile["descriptor"], profile["score"])]

    def remove(self, tokens):
        """Delete a live track after journaling its snapshot."""
        pairs = to_pairs(tokens)
        if pairs is None or not reject_unknown(pairs, REMOVE_KEYS):
            return ["ERR SYNTAX"]
        ok_id, ident = self._read_ident(pairs)
        if not ok_id:
            return ["ERR ARG"]
        track = self.registry.get(ident)
        if track is None:
            return ["ERR NOT_FOUND"]
        self.journal.push("REMOVE", ident, track.copy())
        self.registry.remove(ident)
        return ["OK REMOVE %s" % ident]

    def rollback(self, tokens):
        """Replay journal entries backwards for up to `steps` transitions."""
        pairs = to_pairs(tokens)
        if pairs is None or not reject_unknown(pairs, ROLLBACK_KEYS):
            return ["ERR SYNTAX"]
        steps = read_int(pairs, "steps", 1, 64, False)
        if not steps[0]:
            return ["ERR ARG"]
        count = steps[1] if "steps" in pairs else 1
        if self.journal.is_empty():
            return ["ERR EMPTY"]
        applied = 0
        while applied < count:
            entry = self.journal.pop()
            if entry is None:
                break
            if entry["kind"] == "REGISTER":
                self.registry.remove(entry["id"])
            else:
                self.registry.put(entry["snapshot"])
            self.registry.rollback_total += 1
            applied += 1
        return ["OK ROLLBACK applied=%d remaining=%d" % (applied, self.journal.size())]
