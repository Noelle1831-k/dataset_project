"""Rollup statistics, report policy and canonical text formatting."""
from lexer import int_field, parse_kv, reject_extra
from search import collected_count, top_artifacts, top_runs


def mean_floor(values):
    """Non-negative integer floor mean with a safe empty case."""
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


def summary_line(state):
    values = [item.value for item in state.finds]
    best = max([item.score for item in state.runs], default=0)
    return ("METRICS finds=%d collected=%d mean_value=%d max_value=%d runs=%d best=%d"
            % (len(values), collected_count(state.finds), mean_floor(values),
               max(values, default=0), len(state.runs), best))


def state_line(state):
    return ("STATE turn=%d status=%s site=%s depth=%d oxygen=%d capacity=%d "
            "cargo_count=%d cargo_weight=%d cargo_value=%d finds=%d runs=%d"
            % (state.turn, state.status, state.site, state.depth, state.oxygen,
               state.capacity, state.cargo_count, state.cargo_weight,
               state.cargo_value, len(state.finds), len(state.runs)))


def render_report(engine, tokens):
    """Validate REPORT options and produce the complete text block."""
    if not engine.state.initialized:
        return ["ERR INIT"]
    fields, bad = parse_kv(tokens)
    if fields is None:
        return [f"ERR ARG {bad}"]
    extra = reject_extra(fields, {"min_value", "top"})
    if extra is not None:
        return [f"ERR ARG {extra}"]
    min_value = int_field(fields, "min_value", 0, 0, 1000000000)
    limit = int_field(fields, "top", 3, 1, 10)
    if min_value is None or limit is None:
        return ["ERR ARG report"]
    state = engine.state
    lines = [state_line(state), summary_line(state)]
    for item in top_artifacts(state.finds, min_value, limit):
        lines.append("ARTIFACT id=%d type=%s site=%s weight=%d value=%d collected=%d"
                     % (item.ident, item.kind, item.site, item.weight,
                        item.value, 1 if item.collected else 0))
    for rank, run in enumerate(top_runs(state.runs, limit), 1):
        lines.append("RANK rank=%d run=%d score=%d" % (rank, run.run, run.score))
    lines.append("END")
    return lines
