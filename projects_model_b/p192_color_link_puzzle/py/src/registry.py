"""Indexed chain repository with aggregate counters."""

from domain import Link


class Registry:
    """Sequence-addressed store for cleared colour chains."""

    def __init__(self):
        self.chains = {}
        self.next_seq = 1

    def reset(self):
        self.chains = {}
        self.next_seq = 1

    def add(self, color, size, score, combo):
        link = Link(self.next_seq, color, size, score, combo)
        self.chains[link.id] = link
        self.next_seq += 1
        return link

    def get(self, link_id):
        return self.chains.get(link_id)

    def remove_last(self, link_id):
        """Remove the newest chain during journal replay."""
        self.chains.pop(link_id, None)
        if self.next_seq > 1:
            self.next_seq -= 1

    def all_links(self):
        return [self.chains[key] for key in sorted(self.chains, key=lambda item: int(item[1:]))]

    def count(self):
        return len(self.chains)

    def total_size(self):
        return sum(link.size for link in self.chains.values())

    def total_score(self):
        return sum(link.score for link in self.chains.values())
