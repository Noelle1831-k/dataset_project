"""Stateful dataset operations and policy rules."""

import domain
import metrics
import search


class OperationEngine:
    """Applies protocol commands to the registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, ident, target, k):
        """Register a new dataset after validating its parameters."""
        code = domain.check_new_dataset(ident, target, k, self.registry.datasets)
        if code is not None:
            return ["ERR " + code]
        dataset = domain.Dataset(ident, target, k)
        self.registry.add(dataset)
        return ["OK DATASET id=%s rows=0 k=%d target=%s" % (ident, k, target)]

    def add(self, ident, feats, label):
        """Append a labelled row; any trained model becomes stale."""
        dataset = self.registry.get(ident)
        if dataset is None:
            return ["ERR NOT_FOUND"]
        code = domain.check_new_row(dataset, feats, label)
        if code is not None:
            return ["ERR " + code]
        self.journal.push(ident, "ADD", dataset)
        row = domain.Row(feats, label, len(dataset.rows))
        dataset.rows.append(row)
        dataset.invalidate()
        self.registry.note_add(1)
        return ["OK ADD id=%s rows=%d nf=%d" % (ident, len(dataset.rows), dataset.width())]

    def train(self, ident):
        """Mark a dataset as trained once it holds at least k rows."""
        dataset = self.registry.get(ident)
        if dataset is None:
            return ["ERR NOT_FOUND"]
        if not dataset.rows:
            return ["ERR EMPTY"]
        if len(dataset.rows) < dataset.k:
            return ["ERR EMPTY"]
        self.journal.push(ident, "TRAIN", dataset)
        dataset.trained = True
        dataset.mae_bp = 0
        dataset.exact = 0
        dataset.has_eval = False
        return ["OK TRAIN id=%s rows=%d k=%d target=%s"
                % (ident, len(dataset.rows), dataset.k, dataset.target)]

    def predict(self, ident, feats):
        """Run the integer k-NN regressor against a trained dataset."""
        dataset = self.registry.get(ident)
        if dataset is None:
            return ["ERR NOT_FOUND"]
        if feats is None:
            return ["ERR BAD_ARG"]
        if not dataset.trained:
            return ["ERR STATE"]
        if len(feats) != dataset.width():
            return ["ERR BAD_ARG"]
        used = min(dataset.k, len(dataset.rows))
        neighbors = search.rank_neighbors(feats, dataset.rows, used, -1)
        value = metrics.predict_value(neighbors)
        dist = metrics.total_distance(neighbors)
        return ["OK PREDICT id=%s value=%d used=%d dist=%d" % (ident, value, used, dist)]

    def evaluate(self, ident):
        """Leave-one-out evaluation reporting MAE in basis points."""
        dataset = self.registry.get(ident)
        if dataset is None:
            return ["ERR NOT_FOUND"]
        if not dataset.trained:
            return ["ERR STATE"]
        if len(dataset.rows) < 2:
            return ["ERR EMPTY"]
        total_err = 0
        exact = 0
        count = len(dataset.rows)
        for row in dataset.rows:
            used = min(dataset.k, count - 1)
            neighbors = search.rank_neighbors(row.feats, dataset.rows, used, row.index)
            predicted = metrics.predict_value(neighbors)
            error = abs(predicted - row.label)
            total_err += error
            if error == 0:
                exact += 1
        dataset.mae_bp = metrics.mae_basis_points(total_err, count)
        dataset.exact = exact
        dataset.has_eval = True
        return ["OK EVAL id=%s mae_bp=%d exact=%d samples=%d"
                % (ident, dataset.mae_bp, exact, count)]

    def undo(self, ident):
        """Restore the newest snapshot recorded for one dataset."""
        if not self.registry.has(ident):
            return ["ERR NOT_FOUND"]
        entry = self.journal.pop(ident)
        if entry is None:
            return ["ERR EMPTY"]
        dataset = self.registry.get(ident)
        dataset.adopt(entry["snapshot"])
        return ["OK UNDO id=%s action=%s rows=%d"
                % (ident, entry["action"], len(dataset.rows))]

    def report(self):
        """Render the evaluated leaderboard ordered by (mae_bp, id)."""
        evaluated = self.registry.evaluated()
        ranked = sorted(evaluated, key=lambda ds: (ds.mae_bp, ds.ident))
        lines = [metrics.format_rank(pos + 1, ds) for pos, ds in enumerate(ranked)]
        summary = self.registry.summary()
        lines.append("REPORT datasets=%d evaluated=%d" % (summary["datasets"], summary["evaluated"]))
        return lines
