"""Stateful mutations, policy rules and response assembly."""

from domain import MAX_COMPLEXITY, MIN_COMPLEXITY, build_node, parse_kind
from lexer import fail, parse_deps, parse_ident, parse_int, parse_options

REGISTER_USAGE = "REGISTER id kind complexity [deps=...]"
UPDATE_USAGE = "UPDATE id [kind=...] [complexity=...] [deps=...]"
REMOVE_USAGE = "REMOVE id"
ROLLBACK_USAGE = "ROLLBACK n"


def _state_line(verb, node, registry):
    return "OK {} id={} kind={} complexity={} deps={} nodes={} edges={}".format(
        verb, node.ident, node.kind, node.complexity, node.dep_count,
        registry.count(), registry.edges()
    )


class OperationEngine:
    """Apply validated commands against one registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _check_deps(self, ident, deps):
        for dep in deps:
            if not self.registry.exists(dep):
                fail("DEP_NOT_FOUND", dep)
        node = build_node(ident, "module", 0, deps)
        return node

    def register(self, tokens):
        """Create a node after checking uniqueness and all edges."""
        if len(tokens) not in (3, 4):
            fail("ARGS", REGISTER_USAGE)
        ident = parse_ident(tokens[0])
        kind = parse_kind(tokens[1])
        complexity = parse_int(tokens[2], MIN_COMPLEXITY, MAX_COMPLEXITY, "complexity")
        deps = []
        if len(tokens) == 4:
            opts = parse_options([tokens[3]], {"deps"})
            deps = parse_deps(opts["deps"])
        if self.registry.exists(ident):
            fail("DUPLICATE", ident)
        self._check_deps(ident, deps)
        node = build_node(ident, kind, complexity, deps)
        self.journal.record(self.registry)
        self.registry.add(node)
        return [_state_line("REGISTER", node, self.registry)]

    def update(self, tokens):
        """Patch an existing node with one or more validated fields."""
        if len(tokens) < 2 or len(tokens) > 4:
            fail("ARGS", UPDATE_USAGE)
        ident = parse_ident(tokens[0])
        opts = parse_options(tokens[1:], {"kind", "complexity", "deps"})
        if not opts:
            fail("ARGS", UPDATE_USAGE)
        old = self.registry.get(ident)
        kind = old.kind if "kind" not in opts else parse_kind(opts["kind"])
        complexity = old.complexity
        if "complexity" in opts:
            complexity = parse_int(opts["complexity"], MIN_COMPLEXITY,
                                   MAX_COMPLEXITY, "complexity")
        deps = old.deps if "deps" not in opts else parse_deps(opts["deps"])
        self._check_deps(ident, deps)
        node = build_node(ident, kind, complexity, deps)
        self.journal.record(self.registry)
        self.registry.replace(node)
        return [_state_line("UPDATE", node, self.registry)]

    def remove(self, tokens):
        """Delete a node only when no other node references it."""
        if len(tokens) != 1:
            fail("ARGS", REMOVE_USAGE)
        ident = parse_ident(tokens[0])
        self.registry.get(ident)
        dependents = self.registry.direct_dependents(ident)
        if dependents:
            fail("IN_USE", "{} dependents={}".format(ident, len(dependents)))
        self.journal.record(self.registry)
        self.registry.remove(ident)
        return ["OK REMOVE id={} nodes={} edges={}".format(
            ident, self.registry.count(), self.registry.edges())]

    def rollback(self, tokens):
        """Undo a suffix of successful mutations."""
        if len(tokens) != 1:
            fail("ARGS", ROLLBACK_USAGE)
        steps = parse_int(tokens[0], 1, 100, "steps")
        restored = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK restored={} nodes={} edges={} history={}".format(
            restored, self.registry.count(), self.registry.edges(),
            self.journal.size())]
