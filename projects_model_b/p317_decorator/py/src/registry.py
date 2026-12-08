"""Indexed repositories plus aggregate counters for layout entities."""
from domain import DomainError, MAX_MOTIFS, MAX_PANELS, Motif, Panel


class Registry:
    """Holds the motif library and the frame/panel table."""

    def __init__(self):
        self.motifs = {}
        self.panels = {}
        self.stats = {
            "defines": 0,
            "frames": 0,
            "applies": 0,
            "customizes": 0,
            "removes": 0,
            "rollbacks": 0,
        }

    def add_motif(self, motif):
        """Register a new motif, rejecting duplicates and overflow."""
        if motif.ident in self.motifs:
            raise DomainError("EXISTS")
        if len(self.motifs) >= MAX_MOTIFS:
            raise DomainError("LIMIT")
        self.motifs[motif.ident] = motif
        self.stats["defines"] += 1
        return motif

    def motif(self, ident):
        found = self.motifs.get(ident)
        if found is None:
            raise DomainError("NO_MOTIF")
        return found

    def add_panel(self, name, width, height):
        """Create a panel; the first frame owns that name forever."""
        if name in self.panels:
            raise DomainError("EXISTS")
        if len(self.panels) >= MAX_PANELS:
            raise DomainError("LIMIT")
        panel = Panel(name, width, height)
        self.panels[name] = panel
        self.stats["frames"] += 1
        return panel

    def panel(self, name):
        found = self.panels.get(name)
        if found is None:
            raise DomainError("NO_PANEL")
        return found

    def slot_index(self, panel, slot):
        """Return the list index of a live placement slot."""
        for index, placement in enumerate(panel.placements):
            if placement.slot == slot:
                return index
        raise DomainError("NO_SLOT")

    def library(self):
        return list(self.motifs.values())

    def bump(self, key):
        self.stats[key] += 1
        return self.stats[key]
