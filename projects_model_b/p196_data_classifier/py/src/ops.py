"""Stateful classifier operations and transactional policy."""

import metrics
import search
from journal import create_journal
from registry import empty_registry


class OperationEngine:
    """Owns the repository, trained centroids, and rollback journal."""

    def __init__(self):
        self.registry = empty_registry()
        self.journal = create_journal()
        self.model = None

    def _snapshot(self):
        model = dict(self.model) if self.model is not None else None
        return {"samples": self.registry.snapshot(), "model": model}

    def _checkpoint(self):
        self.journal.record(self._snapshot())

    def register(self, sample):
        """Insert a novel sample as a new transaction."""
        if self.registry.get(sample.ident) is not None:
            return {"ok": False, "error": "EXISTS"}
        self._checkpoint()
        self.registry.add(sample)
        self.model = None
        return {"ok": True, "kind": "REGISTER", "id": sample.ident,
                "label": sample.label, "total": self.registry.count()}

    def update(self, sample):
        """Replace one sample after validating existence."""
        if self.registry.get(sample.ident) is None:
            return {"ok": False, "error": "NOT_FOUND"}
        self._checkpoint()
        self.registry.update(sample)
        self.model = None
        return {"ok": True, "kind": "UPDATE", "id": sample.ident,
                "label": sample.label, "total": self.registry.count()}

    def remove(self, ident):
        """Delete one sample after validating existence."""
        if self.registry.get(ident) is None:
            return {"ok": False, "error": "NOT_FOUND"}
        self._checkpoint()
        self.registry.remove(ident)
        self.model = None
        return {"ok": True, "kind": "REMOVE", "id": ident,
                "total": self.registry.count()}

    def train(self):
        """Fit centroids and compute deterministic resubstitution accuracy."""
        samples = self.registry.all_samples()
        if not samples:
            return {"ok": False, "error": "NO_DATA"}
        self.model = search.rebuild_model(samples)
        accuracy = metrics.accuracy_bps(samples, self.model)
        return {"ok": True, "kind": "TRAIN", "classes": len(self.model),
                "samples": len(samples), "accuracy_bps": accuracy}

    def predict(self, x, y):
        """Classify a point with the current trained model."""
        if self.model is None:
            return {"ok": False, "error": "NO_MODEL"}
        label, distance = search.nearest_centroid(self.model, x, y)
        return {"ok": True, "kind": "PREDICT", "label": label,
                "distance": distance, "centroids": len(self.model)}

    def leaderboard(self, limit, min_count):
        """Return the highest-support trained classes."""
        if self.model is None:
            return {"ok": False, "error": "NO_MODEL"}
        rows = search.rank_classes(
            self.registry.all_samples(), self.model, limit, min_count
        )
        return {"ok": True, "kind": "LEADERBOARD", "rows": rows}

    def rollback(self, steps):
        """Restore recent snapshots, reporting the actual count."""
        snapshot, restored = self.journal.restore(steps)
        if snapshot is None:
            return {"ok": False, "error": "NO_HISTORY"}
        self.registry.restore(snapshot["samples"])
        self.model = dict(snapshot["model"]) if snapshot["model"] else None
        return {"ok": True, "kind": "ROLLBACK", "restored": restored,
                "total": self.registry.count(), "trained": self.model is not None}
