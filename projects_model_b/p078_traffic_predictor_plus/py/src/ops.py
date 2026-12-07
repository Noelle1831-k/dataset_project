"""Stateful traffic operations, policy validation, and alert thresholds."""

from dataclasses import replace

import domain
import lexer
from lexer import ProtocolError


class OperationEngine:
    """Applies CRUD mutations to a repository while journaling prior states."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, pairs):
        """Create one segment and return protocol response lines."""
        lexer.reject_extra(pairs, {"id", "from", "to", "length", "speed",
                                   "capacity", "volume", "incidents", "status"})
        sid = lexer.parse_id(pairs, "id")
        origin = lexer.parse_id(pairs, "from")
        dest = lexer.parse_id(pairs, "to")
        length = lexer.parse_int(pairs, "length", 1, 200000, True)
        speed = lexer.parse_int(pairs, "speed", 1, 200, True)
        capacity = lexer.parse_int(pairs, "capacity", 1, 100000, True)
        volume = lexer.parse_int(pairs, "volume", 0, 100000, False, 0)
        incidents = lexer.parse_int(pairs, "incidents", 0, 10, False, 0)
        status = lexer.parse_status(pairs, domain.STATUS_OPEN)
        segment = domain.Segment(sid, origin, dest, length, speed, capacity,
                                 volume, incidents, status,
                                 self.repository.allocate_seq())
        if not domain.invariant(segment):
            raise ProtocolError("STATE")
        self.repository.add(segment)
        self.journal.record("REGISTER", sid, None, segment)
        return self._mutation_lines("REGISTER", segment)

    def update(self, pairs):
        """Apply a partial update with copy-on-write rollback capture."""
        lexer.reject_extra(pairs, {"id", "from", "to", "length", "speed",
                                   "capacity", "volume", "incidents", "status"})
        sid = lexer.parse_id(pairs, "id")
        editable = {"from", "to", "length", "speed", "capacity",
                    "volume", "incidents", "status"}
        if not any(key in pairs for key in editable):
            raise ProtocolError("SYNTAX")
        before = self.repository.get(sid)
        after = replace(before)
        after.origin = lexer.parse_id(pairs, "from", False, before.origin)
        after.dest = lexer.parse_id(pairs, "to", False, before.dest)
        after.length_m = lexer.parse_int(pairs, "length", 1, 200000, False, before.length_m)
        after.speed_kph = lexer.parse_int(pairs, "speed", 1, 200, False, before.speed_kph)
        after.capacity_vph = lexer.parse_int(pairs, "capacity", 1, 100000, False, before.capacity_vph)
        after.volume_vph = lexer.parse_int(pairs, "volume", 0, 100000, False, before.volume_vph)
        after.incidents = lexer.parse_int(pairs, "incidents", 0, 10, False, before.incidents)
        after.status = lexer.parse_status(pairs, before.status)
        if not domain.invariant(after):
            raise ProtocolError("STATE")
        self.repository.restore(after)
        self.journal.record("UPDATE", sid, before, after)
        return self._mutation_lines("UPDATE", after)

    def remove(self, pairs):
        """Delete a segment, preserving it for future rollback."""
        lexer.reject_extra(pairs, {"id"})
        sid = lexer.parse_id(pairs, "id")
        before = self.repository.get(sid)
        self.repository.drop(sid)
        self.journal.record("REMOVE", sid, before, None)
        return ["OK REMOVE id=" + sid]

    def rollback(self, pairs):
        """Reverse the most recent successful mutations."""
        lexer.reject_extra(pairs, {"n"})
        count = lexer.parse_int(pairs, "n", 1, 100, False, 1)
        if self.journal.empty():
            raise ProtocolError("EMPTY")
        reverted = self.journal.rewind(self.repository, count)
        return ["OK ROLLBACK reverted=%d remaining=%d" % (reverted, self.journal.size())]

    def _mutation_lines(self, verb, segment):
        """Render mutation acknowledgement plus a threshold alert when needed."""
        lines = ["OK %s id=%s" % (verb, segment.sid)]
        if self.requires_alert(segment):
            score = domain.congestion_bps(segment, 1)
            lines.append("ALERT id=%s congestion_bps=%d" % (segment.sid, score))
        return lines

    def requires_alert(self, segment):
        """Trigger an alert at severe congestion or a closed carriageway."""
        return segment.status == domain.STATUS_CLOSED or domain.congestion_bps(segment, 1) >= 8500
