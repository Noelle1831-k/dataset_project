"""Stateful mutation operations and alert policy application."""
from domain import absorb_sample, make_series, parse_mode, score_bps
from lexer import ParseError, collect_params, parse_int, valid_name
from registry import build_registry
from journal import create_journal

MUTATION_KEYS = {"id", "metric", "baseline", "threshold", "mode"}


class OperationEngine:
    """Coordinates repository changes and journal checkpoints."""

    def __init__(self):
        self.registry = build_registry()
        self.journal = create_journal()

    def _check_keys(self, params, required, allowed):
        """Enforce required keys and reject unexpected parameters."""
        if not required.issubset(params) or not set(params).issubset(allowed):
            raise ParseError("BAD_ARG")

    def register(self, tokens):
        """Create a named metric stream with its anomaly policy."""
        params = collect_params(tokens)
        self._check_keys(params, {"id", "metric", "baseline", "threshold"}, MUTATION_KEYS)
        ident, metric = params["id"], params["metric"]
        if not valid_name(ident) or not valid_name(metric):
            raise ParseError("BAD_ARG")
        baseline = parse_int(params["baseline"])
        threshold = parse_int(params["threshold"], 1, 1_000_000_000)
        mode = parse_mode(params.get("mode", "BOTH"))
        series = make_series(ident, metric, baseline, threshold, mode)
        self.registry.add(series)
        self.journal.record(self.registry, "REGISTER")
        return [f"OK REGISTER id={ident} metric={metric} baseline={baseline} threshold={threshold} mode={mode}"]

    def sample(self, tokens):
        """Ingest one reading, detect a threshold breach and update alerts."""
        params = collect_params(tokens)
        self._check_keys(params, {"id", "value"}, {"id", "value"})
        ident = params["id"]
        if not valid_name(ident):
            raise ParseError("BAD_ARG")
        value = parse_int(params["value"])
        series = self.registry.get(ident)
        score = absorb_sample(series, value)
        status = "ALERT" if score >= 10000 else "NORMAL"
        self.journal.record(self.registry, "SAMPLE")
        return [f"SAMPLE id={ident} value={value} score={score} status={status} alerts={series.alerts}"]

    def update(self, tokens):
        """Patch one or more policy fields and refresh the latest score."""
        params = collect_params(tokens)
        if not params or not set(params).issubset(MUTATION_KEYS):
            raise ParseError("BAD_ARG")
        ident = params.pop("id", None)
        if ident is None or not valid_name(ident):
            raise ParseError("BAD_ARG")
        series = self.registry.get(ident)
        if "metric" in params:
            if not valid_name(params["metric"]):
                raise ParseError("BAD_ARG")
            self.registry.retag(series, params["metric"])
        if "baseline" in params:
            series.baseline = parse_int(params["baseline"])
        if "threshold" in params:
            series.threshold = parse_int(params["threshold"], 1, 1_000_000_000)
        if "mode" in params:
            series.mode = parse_mode(params["mode"])
        if series.has_samples():
            series.score = score_bps(series.latest, series.baseline, series.threshold, series.mode)
        self.journal.record(self.registry, "UPDATE")
        return [f"OK UPDATE id={ident} baseline={series.baseline} threshold={series.threshold} mode={series.mode}"]

    def remove(self, tokens):
        """Delete a stream while preserving an undo snapshot."""
        params = collect_params(tokens)
        self._check_keys(params, {"id"}, MUTATION_KEYS)
        ident = params["id"]
        if not valid_name(ident):
            raise ParseError("BAD_ARG")
        self.registry.remove(ident)
        self.journal.record(self.registry, "REMOVE")
        return [f"OK REMOVE id={ident}"]

    def rollback(self, tokens):
        """Replay the journal backward by a requested transaction count."""
        params = collect_params(tokens)
        self._check_keys(params, {"steps"}, {"steps"})
        steps = parse_int(params["steps"], 1, 100000)
        undone, remaining = self.journal.rollback(self.registry, steps)
        return [f"OK ROLLBACK undone={undone} remaining={remaining}"]
