"""Stateful creature operations, policy checks and mutation alerts."""

import domain
import lexer

CREATE_KEYS = ("id", "name", "species", "head", "body", "wings", "tail",
               "pattern", "hue")
EVOLVE_KEYS = ("id", "part")
REMOVE_KEYS = ("id",)
ROLLBACK_KEYS = ("steps",)

HUE_LIMIT = domain.HUE_MAX
PATTERN_LIMIT = domain.PATTERN_MAX
TIER_LIMIT = domain.TIER_MAX


class OperationEngine:
    """Applies commands to a registry while journaling every mutation."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, fields):
        """Register a validated creature and return protocol output lines."""
        lexer.require_keys(fields, CREATE_KEYS)
        cid = lexer.text_field(fields, "id")
        name = lexer.text_field(fields, "name")
        species = lexer.text_field(fields, "species")
        head = lexer.bounded_int(fields, "head", domain.TIER_MIN, TIER_LIMIT)
        body = lexer.bounded_int(fields, "body", domain.TIER_MIN, TIER_LIMIT)
        wings = lexer.bounded_int(fields, "wings", domain.TIER_MIN, TIER_LIMIT)
        tail = lexer.bounded_int(fields, "tail", domain.TIER_MIN, TIER_LIMIT)
        pattern = lexer.bounded_int(fields, "pattern", domain.PATTERN_MIN, PATTERN_LIMIT)
        hue = lexer.bounded_int(fields, "hue", 0, HUE_LIMIT)
        if not lexer.token_ok(cid) or not lexer.token_ok(name):
            raise lexer.LexError("ARG")
        if not domain.species_known(species):
            raise lexer.LexError("ARG")
        if self.registry.has(cid):
            raise lexer.LexError("DUP")
        if self.registry.is_full():
            raise lexer.LexError("FULL")
        creature = domain.Creature(cid, name, species, head, body, wings, tail,
                                   pattern, hue)
        self.journal.record(self.registry.snapshot())
        self.registry.add(creature)
        return ["OK CREATE id=%s score=%d" % (cid, domain.score(creature))]

    def evolve(self, fields):
        """Raise one part tier and bump the generation counter."""
        lexer.require_keys(fields, EVOLVE_KEYS)
        cid = lexer.text_field(fields, "id")
        part = lexer.text_field(fields, "part")
        if not lexer.token_ok(cid) or not domain.part_known(part):
            raise lexer.LexError("ARG")
        creature = self.registry.get(cid)
        if creature is None:
            raise lexer.LexError("NOTFOUND")
        if domain.part_tier(creature, part) >= TIER_LIMIT:
            raise lexer.LexError("RANGE")
        self.journal.record(self.registry.snapshot())
        domain.raise_tier(creature, part)
        tier = domain.part_tier(creature, part)
        return ["OK EVOLVE id=%s part=%s tier=%d score=%d"
                % (cid, part, tier, domain.score(creature))]

    def remove(self, fields):
        """Delete a creature, journaling the state it leaves behind."""
        lexer.require_keys(fields, REMOVE_KEYS)
        cid = lexer.text_field(fields, "id")
        if not lexer.token_ok(cid):
            raise lexer.LexError("ARG")
        if not self.registry.has(cid):
            raise lexer.LexError("NOTFOUND")
        self.journal.record(self.registry.snapshot())
        self.registry.remove(cid)
        return ["OK REMOVE id=%s" % cid]

    def rollback(self, fields):
        """Replay stored snapshots to undo the requested number of steps."""
        lexer.require_keys(fields, ROLLBACK_KEYS)
        steps = lexer.bounded_int(fields, "steps", 1, 64)
        snapshots, undone = self.journal.undo(steps)
        for snapshot in snapshots:
            self.registry.restore(snapshot)
        return ["OK ROLLBACK undone=%d remaining=%d" % (undone, self.journal.depth())]
