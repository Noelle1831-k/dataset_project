"""Indexed repositories for variables and calculation records."""
from domain import Calculation, Variable


class Registry:
    """Owns calculator state and lightweight aggregate counters."""

    def __init__(self):
        self.variables = {}
        self.calculations = {}
        self.revision = 0
        self.set_count = 0
        self.eval_count = 0

    def set_variable(self, name, value):
        """Insert or replace a variable and advance the revision."""
        self.variables[name] = Variable(name, value)
        self.set_count += 1
        self.revision += 1

    def get_variable(self, name):
        """Look up a variable or return None."""
        return self.variables.get(name)

    def add_calculation(self, calc):
        """Store a calculation under its unique id."""
        self.calculations[calc.calc_id] = calc
        self.eval_count += 1
        self.revision += 1

    def get_calculation(self, calc_id):
        """Look up a calculation or return None."""
        return self.calculations.get(calc_id)

    def all_calculations(self):
        """Return records in their stable insertion order."""
        return list(self.calculations.values())

    def export_state(self):
        """Build a detached snapshot suitable for journaling."""
        variables = {k: Variable(v.name, v.value) for k, v in self.variables.items()}
        calcs = [Calculation(c.calc_id, c.expr, c.value, c.band)
                 for c in self.calculations.values()]
        return {
            "variables": variables,
            "calculations": calcs,
            "revision": self.revision,
            "set_count": self.set_count,
            "eval_count": self.eval_count,
        }

    def import_state(self, state):
        """Restore a journal snapshot into this registry."""
        self.variables = {k: Variable(v.name, v.value)
                          for k, v in state["variables"].items()}
        self.calculations = {c.calc_id: Calculation(c.calc_id, c.expr, c.value, c.band)
                             for c in state["calculations"]}
        self.revision = state["revision"]
        self.set_count = state["set_count"]
        self.eval_count = state["eval_count"]
