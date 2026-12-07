"""NotebookMind stateful operations, policy rules and undo-aware mutations."""
from domain import COLORS, TOOLS, Idea, Notebook, Page, with_updates
from journal import JournalLog
from lexer import (ORDER_MAX, ORDER_MIN, WEIGHT_MAX, WEIGHT_MIN, gather, in_range,
                   parse_int, valid_id, valid_label)
from registry import Registry, err_line

PAGE_IDEA_CAP = 64
ALERT_THRESHOLD = 2000


class OperationEngine:
    """Command handlers that validate first, then commit through the journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def handle(self, verb, fields):
        """Route one already-tokenized command to its handler."""
        routes = {
            "NOTEBOOK": self.cmd_notebook,
            "PAGE": self.cmd_page,
            "IDEA": self.cmd_idea,
            "UPDATE": self.cmd_update,
            "REMOVE": self.cmd_remove,
            "ROLLBACK": self.cmd_rollback,
        }
        handler = routes.get(verb)
        if handler is None:
            return [err_line("SYNTAX")]
        return handler(fields)

    def decode(self, fields, required, optional=()):
        """Validate the key set; returns (data, error_line)."""
        data = gather(fields, set(required) | set(optional))
        if data is None:
            return None, err_line("SYNTAX")
        for key in required:
            if key not in data:
                return None, err_line("ARG")
        return data, None

    def page_total(self, page_id):
        """Summed weight of every idea currently on a page."""
        return sum(idea.weight for idea in self.registry.page_ideas(page_id))

    def alert(self, page_id, before, after):
        """Emit a threshold alert when a page crosses the alert band upward."""
        if before < ALERT_THRESHOLD <= after:
            return ["ALERT page=%s total=%d" % (page_id, after)]
        return []

    def cmd_notebook(self, fields):
        """Create a colour-coded notebook."""
        data, err = self.decode(fields, ("id", "title", "color"))
        if err is not None:
            return [err]
        nb_id = data["id"]
        if not valid_id(nb_id) or not valid_label(data["title"]):
            return [err_line("ARG")]
        if data["color"] not in COLORS:
            return [err_line("COLOR", "color=" + data["color"])]
        if self.registry.notebook(nb_id) is not None:
            return [err_line("DUP", "id=" + nb_id)]
        if self.registry.capacity_left("notebook") < 1:
            return [err_line("LIMIT")]
        self.journal.record("NOTEBOOK", self.registry)
        self.registry.add_notebook(Notebook(nb_id, data["title"], data["color"]))
        return ["OK NOTEBOOK id=%s color=%s" % (nb_id, data["color"])]

    def cmd_page(self, fields):
        """Create a page inside an existing notebook."""
        data, err = self.decode(fields, ("id", "nb", "order", "title"))
        if err is not None:
            return [err]
        order = parse_int(data["order"])
        if not valid_id(data["id"]) or not valid_label(data["title"]):
            return [err_line("ARG")]
        if not in_range(order, ORDER_MIN, ORDER_MAX):
            return [err_line("ARG")]
        if self.registry.notebook(data["nb"]) is None:
            return [err_line("NOTFOUND", "id=" + data["nb"])]
        if self.registry.page(data["id"]) is not None:
            return [err_line("DUP", "id=" + data["id"])]
        if self.registry.capacity_left("page") < 1:
            return [err_line("LIMIT")]
        self.journal.record("PAGE", self.registry)
        self.registry.add_page(Page(data["id"], data["nb"], order, data["title"]))
        return ["OK PAGE id=%s nb=%s order=%d" % (data["id"], data["nb"], order)]

    def cmd_idea(self, fields):
        """Add a weighted idea node to a page."""
        data, err = self.decode(fields, ("id", "page", "tool", "weight", "label", "color"))
        if err is not None:
            return [err]
        weight = parse_int(data["weight"])
        if not valid_id(data["id"]) or not valid_label(data["label"]):
            return [err_line("ARG")]
        if not in_range(weight, WEIGHT_MIN, WEIGHT_MAX):
            return [err_line("ARG")]
        if data["tool"] not in TOOLS:
            return [err_line("TOOL", "tool=" + data["tool"])]
        if data["color"] not in COLORS:
            return [err_line("COLOR", "color=" + data["color"])]
        page = self.registry.page(data["page"])
        if page is None:
            return [err_line("NOTFOUND", "id=" + data["page"])]
        if self.registry.idea(data["id"]) is not None:
            return [err_line("DUP", "id=" + data["id"])]
        if len(self.registry.page_ideas(page.page_id)) >= PAGE_IDEA_CAP:
            return [err_line("LIMIT")]
        if self.registry.capacity_left("idea") < 1:
            return [err_line("LIMIT")]
        before = self.page_total(page.page_id)
        self.journal.record("IDEA", self.registry)
        idea = Idea(data["id"], page.page_id, data["tool"], weight, data["label"], data["color"], 0)
        self.registry.add_idea(idea)
        lines = ["OK IDEA id=%s page=%s weight=%d" % (idea.idea_id, page.page_id, weight)]
        return lines + self.alert(page.page_id, before, before + weight)

    def cmd_update(self, fields):
        """Patch an existing idea node and report the weight delta."""
        data, err = self.decode(fields, ("id",), ("weight", "label", "color", "tool"))
        if err is not None:
            return [err]
        if len(data) == 1:
            return [err_line("ARG")]
        changes = {}
        if "weight" in data:
            weight = parse_int(data["weight"])
            if not in_range(weight, WEIGHT_MIN, WEIGHT_MAX):
                return [err_line("ARG")]
            changes["weight"] = weight
        if "label" in data:
            if not valid_label(data["label"]):
                return [err_line("ARG")]
            changes["label"] = data["label"]
        if "color" in data:
            if data["color"] not in COLORS:
                return [err_line("COLOR", "color=" + data["color"])]
            changes["color"] = data["color"]
        if "tool" in data:
            if data["tool"] not in TOOLS:
                return [err_line("TOOL", "tool=" + data["tool"])]
            changes["tool"] = data["tool"]
        idea = self.registry.idea(data["id"])
        if idea is None:
            return [err_line("NOTFOUND", "id=" + data["id"])]
        before = self.page_total(idea.page_id)
        self.journal.record("UPDATE", self.registry)
        updated = with_updates(idea, changes)
        self.registry.ideas[idea.idea_id] = updated
        delta = updated.weight - idea.weight
        after = before + delta
        lines = ["OK UPDATE id=%s weight=%d delta=%d" % (updated.idea_id, updated.weight, delta)]
        return lines + self.alert(idea.page_id, before, after)

    def cmd_remove(self, fields):
        """Delete an idea, page or notebook with cascade counting."""
        kinds = ("idea", "page", "notebook")
        data = gather(fields, set(kinds))
        if data is None:
            return [err_line("SYNTAX")]
        present = [k for k in kinds if k in data]
        if len(present) != 1:
            return [err_line("ARG")]
        kind = present[0]
        target = data[kind]
        if not valid_id(target):
            return [err_line("ARG")]
        table = {"idea": self.registry.idea, "page": self.registry.page,
                 "notebook": self.registry.notebook}
        if table[kind](target) is None:
            return [err_line("NOTFOUND", "id=" + target)]
        self.journal.record("REMOVE", self.registry)
        if kind == "idea":
            removed = self.registry.remove_idea(target)
        elif kind == "page":
            removed = self.registry.remove_page(target)
        else:
            removed = self.registry.remove_notebook(target)
        return ["OK REMOVE kind=%s id=%s items=%d" % (kind, target, removed)]

    def cmd_rollback(self, fields):
        """Replay history backwards by a number of mutation steps."""
        data, err = self.decode(fields, ("steps",))
        if err is not None:
            return [err]
        steps = parse_int(data["steps"])
        if steps is None or steps < 1:
            return [err_line("ARG")]
        restored = self.journal.rollback(steps)
        if restored is None:
            return [err_line("STATE")]
        self.registry = restored
        return ["OK ROLLBACK steps=%d seq=%d history=%d"
                % (steps, restored.seq, self.journal.depth())]
