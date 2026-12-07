"""Stateful layout commands and alignment policy."""

from dataclasses import replace

from domain import build_element, update_element
from lexer import LexError, check_keys, parse_id, parse_int, parse_target

AXES = ("left", "right", "top", "bottom")
MODES = ("min", "max", "mean")


class OperationEngine:
    """Applies validated mutations to the registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self, label):
        self.journal.record(label, self.registry.state())

    def register(self, fields):
        element = build_element(fields)
        if self.registry.contains(element.eid):
            raise LexError("ID_EXISTS")
        self._commit("register")
        self.registry.add(element)
        return f"OK REGISTER id={element.eid}"

    def update(self, fields):
        if "id" not in fields:
            raise LexError("ARG")
        eid = parse_id(fields["id"])
        current = self.registry.get(eid)
        if current is None:
            raise LexError("NOT_FOUND")
        rest = {key: value for key, value in fields.items() if key != "id"}
        updated = update_element(current, rest)
        self._commit("update")
        self.registry.add(updated)
        return f"OK UPDATE id={eid}"

    def remove(self, fields):
        check_keys(fields, ("id",))
        eid = parse_id(fields["id"])
        if not self.registry.contains(eid):
            raise LexError("NOT_FOUND")
        self._commit("remove")
        self.registry.remove(eid)
        return f"OK REMOVE id={eid}"

    def align(self, fields):
        check_keys(fields, ("target", "axis", "mode"))
        target = parse_target(fields["target"])
        axis = fields["axis"]
        mode = fields["mode"]
        if axis not in AXES or mode not in MODES:
            raise LexError("ARG")
        selected = self._select(target)
        if not selected:
            raise LexError("EMPTY")
        edges = []
        for element in selected:
            if axis == "left":
                edges.append(element.x)
            elif axis == "right":
                edges.append(element.right)
            elif axis == "top":
                edges.append(element.y)
            else:
                edges.append(element.bottom)
        if mode == "min":
            value = min(edges)
        elif mode == "max":
            value = max(edges)
        else:
            value = sum(edges) // len(edges)
        replacements = {}
        for element in selected:
            if axis == "left":
                x, y = value, element.y
            elif axis == "right":
                x, y = value - element.w, element.y
            elif axis == "top":
                x, y = element.x, value
            else:
                x, y = element.x, value - element.h
            if x < 0 or x > 9999 or y < 0 or y > 9999:
                raise LexError("RANGE")
            replacements[element.eid] = replace(element, x=x, y=y)
        self._commit("align")
        for element in replacements.values():
            self.registry.add(element)
        return (
            f"OK ALIGN target={fields['target']} axis={axis} mode={mode} "
            f"moved={len(replacements)} value={value}"
        )

    def _select(self, target):
        scope, operand = target
        if scope == "all":
            return self.registry.all()
        if scope == "kind":
            return [item for item in self.registry.all() if item.kind == operand]
        item = self.registry.get(operand)
        return [] if item is None else [item]

    def rollback(self, fields):
        check_keys(fields, ("steps",))
        steps = parse_int(fields["steps"], "steps")
        if steps < 1:
            raise LexError("ARG")
        depth = self.journal.rollback(steps, self.registry)
        if depth < 1:
            raise LexError("RANGE")
        return f"OK ROLLBACK steps={steps} count={depth}"
