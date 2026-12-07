"""Stateful command operations, policy transitions and response rendering."""
from lexer import TokenError, parse_int, parse_text, parse_choice
from domain import (build_match, apply_fields, edges, model_probabilities,
                    recommended, STATUS_OPEN, STATUS_SETTLED, STATUS_VOID, STATUSES)
from registry import Repository
from journal import JournalLog
from search import filter_records, leaderboard, top_edge, top_probability
from metrics import summarize, render_report, render_filter_row

SORTS = ("id", "prob", "edge")
MODES = ("filter", "board", "report")


def _only(tokens, allowed):
    for key in tokens:
        if key not in allowed:
            raise TokenError("BAD_ARG")


def _match_id(tokens):
    if "id" not in tokens:
        raise TokenError("BAD_ARG")
    return parse_text(tokens["id"])


class OperationEngine:
    """Coordinates repository mutations, journal rollback and analytics."""

    def __init__(self):
        self.repository = Repository()
        self.journal = JournalLog()

    def register(self, tokens):
        match = build_match(tokens)
        if self.repository.contains(match.match_id):
            raise TokenError("DUPLICATE")
        self.journal.capture(self.repository.snapshot())
        self.repository.add(match)
        return ["OK REGISTER id={} total={}".format(match.match_id, len(self.repository))]

    def update(self, tokens):
        match_id = _match_id(tokens)
        fields = {key: value for key, value in tokens.items() if key != "id"}
        if not fields:
            raise TokenError("BAD_ARG")
        current = self.repository.get(match_id)
        if current.status == STATUS_SETTLED:
            raise TokenError("CONFLICT")
        incoming = fields.get("status", current.status)
        if incoming not in STATUSES:
            raise TokenError("BAD_ARG")
        if incoming == STATUS_SETTLED and current.status != STATUS_OPEN:
            raise TokenError("CONFLICT")
        revised = apply_fields(current, fields)
        self.journal.capture(self.repository.snapshot())
        updated = self.repository.replace(revised)
        return ["OK UPDATE id={} status={} rev={}".format(
            updated.match_id, updated.status, updated.revision)]

    def remove(self, tokens):
        match_id = _match_id(tokens)
        self.repository.get(match_id)
        self.journal.capture(self.repository.snapshot())
        self.repository.remove(match_id)
        return ["OK REMOVE id={} total={}".format(match_id, len(self.repository))]

    def evaluate(self, tokens):
        _only(tokens, ("id", "stake"))
        match = self.repository.get(_match_id(tokens))
        stake = parse_int(tokens.get("stake", "100"), 0, 100000)
        probs = model_probabilities(match)
        edge_values = edges(match)
        pick = recommended(match)
        selected = edge_values[("HOME", "DRAW", "AWAY").index(pick)]
        return ["OK EVAL id={} home={} draw={} away={} pick={} edge={} stake={}".format(
            match.match_id, probs[0], probs[1], probs[2], pick, selected, stake)]

    def query(self, tokens):
        mode = parse_choice(tokens.get("mode", "filter"), MODES)
        if mode == "report":
            _only(tokens, ("mode",))
            if len(self.repository) == 0:
                raise TokenError("EMPTY")
            return [render_report(summarize(self.repository.all()))]
        if mode == "board":
            _only(tokens, ("mode", "league", "k"))
            league = parse_text(tokens["league"]) if "league" in tokens else None
            k = parse_int(tokens.get("k", "5"), 1, 10)
            rows = leaderboard(self.repository.all(), league, k)
            lines = ["ROW rank={} id={} edge={} prob={}".format(
                rank, match.match_id, top_edge(match), top_probability(match))
                for rank, match in enumerate(rows, 1)]
            return lines + ["OK QUERY count={}".format(len(rows))]
        _only(tokens, ("mode", "league", "status", "sort", "limit"))
        league = parse_text(tokens["league"]) if "league" in tokens else None
        status = parse_choice(tokens["status"], STATUSES) if "status" in tokens else None
        sort = parse_choice(tokens.get("sort", "id"), SORTS)
        limit = parse_int(tokens.get("limit", "64"), 1, 64)
        rows = filter_records(self.repository.all(), league, status, sort, limit)
        lines = [render_filter_row(match, top_probability(match), top_edge(match))
                 for match in rows]
        return lines + ["OK QUERY count={}".format(len(rows))]

    def rollback(self, tokens):
        _only(tokens, ("steps",))
        steps = parse_int(tokens.get("steps", "1"), 1, 32)
        snapshot, actual = self.journal.rewind(steps)
        self.repository.restore(snapshot)
        return ["OK ROLLBACK steps={} total={}".format(actual, len(self.repository))]
