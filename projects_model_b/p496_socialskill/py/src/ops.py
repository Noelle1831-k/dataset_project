"""Stateful mutation operations, policy checks, and journal integration."""

import domain
from lexer import ProtocolError, parse_int, valid_id, valid_name


class OperationEngine:
    """Applies validated domain mutations against one registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _skill(self, raw):
        if raw not in domain.SKILLS:
            raise ProtocolError("VALUE")
        return raw

    def register(self, args):
        """Register a unique member and print a compact acknowledgement."""
        uid = valid_id(args["id"])
        name = valid_name(args["name"])
        focus = self._skill(args["focus"])
        if self.registry.has(uid):
            raise ProtocolError("EXISTS")
        self.journal.capture(self.registry)
        self.registry.add(domain.create_user(uid, name, focus))
        return ["OK REGISTER %s" % uid]

    def practice(self, args):
        """Add bounded practice points to one skill lane."""
        uid = valid_id(args["id"])
        skill = self._skill(args["skill"])
        points = parse_int(args["points"])
        if points < 1 or points > 100:
            raise ProtocolError("RANGE")
        user = self.registry.get(uid)
        if domain.total_points(user) + points > domain.MAX_TOTAL:
            raise ProtocolError("LIMIT")
        self.journal.capture(self.registry)
        user.points[skill] += points
        total = user.points[skill]
        return ["OK PRACTICE %s %s %d total=%d" % (uid, skill, points, total)]

    def goal(self, args):
        """Replace a skill goal after checking integer bounds."""
        uid = valid_id(args["id"])
        skill = self._skill(args["skill"])
        target = parse_int(args["target"])
        if target < 1 or target > 1000:
            raise ProtocolError("RANGE")
        user = self.registry.get(uid)
        self.journal.capture(self.registry)
        user.goals[skill] = target
        return ["OK GOAL %s %s %d" % (uid, skill, target)]

    def rollback(self, args):
        """Restore one or more recorded snapshots."""
        steps = parse_int(args.get("steps", "1"))
        if steps < 1 or steps > 50:
            raise ProtocolError("RANGE")
        restored = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK %d" % restored]
