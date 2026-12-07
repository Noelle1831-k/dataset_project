"""Indexed repository for exercises and clients with clone support."""
import domain


class Registry:
    """Dictionary-backed store; snapshots are taken through clone()."""

    def __init__(self):
        self.exercises = {}
        self.clients = {}

    def clone(self):
        """Return an independent copy suitable for journal snapshots."""
        copy = Registry()
        copy.exercises = {key: dict(value) for key, value in self.exercises.items()}
        copy.clients = {key: domain.clone_client(value) for key, value in self.clients.items()}
        return copy

    def usable(self, client):
        """Exercises whose level and equipment constraints admit the client."""
        return [ex for ex in self.exercises.values() if domain.compatible(client, ex)]

    def exercise_count(self):
        return len(self.exercises)

    def client_count(self):
        return len(self.clients)

    def total_volume(self):
        """Lifetime lifted volume across every client."""
        return sum(client["total"] for client in self.clients.values())
