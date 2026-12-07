"""Indexed entity repository with snapshots and aggregate counters."""

import copy

from domain import ACTIVE, HOME, DESTROYED


class Registry:
    """Owns all realms and armies and exposes indexed lookup helpers."""

    def __init__(self):
        self.realms = {}
        self.armies = {}

    def add_realm(self, realm):
        """Insert a validated realm into the primary name index."""
        self.realms[realm.name] = realm

    def add_army(self, army):
        """Insert a validated army into the primary identifier index."""
        self.armies[army.ident] = army

    def find_realm(self, name):
        """Look up a realm or return None."""
        return self.realms.get(name)

    def find_army(self, ident):
        """Look up an army or return None."""
        return self.armies.get(ident)

    def count_realm_armies(self, realm_name):
        """Count all armies owned by a realm, including destroyed ones."""
        total = 0
        for army in self.armies.values():
            if army.realm == realm_name:
                total += 1
        return total

    def living_troops(self, realm_name):
        """Sum surviving home troops for a realm's score."""
        total = 0
        for army in self.armies.values():
            if army.realm == realm_name and army.status == HOME:
                total += army.troops
        return total

    def active_armies(self):
        """Return armies that have not been destroyed."""
        return [army for army in self.armies.values()
                if army.status != DESTROYED]

    def active_realms(self):
        """Return realms whose capitals remain unconquered."""
        return [realm for realm in self.realms.values()
                if realm.status == ACTIVE]

    def snapshot(self):
        """Capture a detached deep copy of both entity indexes."""
        return {"realms": copy.deepcopy(self.realms),
                "armies": copy.deepcopy(self.armies)}

    def restore(self, state):
        """Replace the live indexes with a detached snapshot copy."""
        self.realms = copy.deepcopy(state["realms"])
        self.armies = copy.deepcopy(state["armies"])
