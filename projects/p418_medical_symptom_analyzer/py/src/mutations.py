"""Validated state transitions for conditions and analysis cases."""

from parser import ParseError, parse_case_id, parse_cost, parse_csv, parse_severity, parse_word
from store import Case, Condition
from ranking import rank_conditions


def condition_from_args(args):
    """Validate the five positional condition fields."""
    if len(args) != 5:
        raise ParseError("SYNTAX")
    cond_id = parse_word(args[0])
    name = parse_word(args[1])
    severity = parse_severity(args[2])
    cost = parse_cost(args[3])
    symptoms = parse_csv(args[4])
    return Condition(cond_id, name, severity, cost, symptoms)


def add_condition(store, history, args):
    """Create a unique condition and record its deletion inverse."""
    condition = condition_from_args(args)
    if store.has_condition(condition.cond_id):
        raise ParseError("DUP_ID")
    store.put_condition(condition)
    history.record("ADD", condition.cond_id)
    return ["OK ADD %s" % condition.cond_id]


def update_condition(store, history, args):
    """Replace a condition while retaining its pre-update snapshot."""
    condition = condition_from_args(args)
    before = store.get_condition(condition.cond_id)
    if before is None:
        raise ParseError("NOT_FOUND")
    store.put_condition(condition)
    history.record("UPDATE", condition.cond_id, before.clone())
    return ["OK UPDATE %s" % condition.cond_id]


def delete_condition(store, history, args):
    """Delete an existing condition and retain it for rollback."""
    if len(args) != 1:
        raise ParseError("SYNTAX")
    cond_id = parse_word(args[0])
    before = store.get_condition(cond_id)
    if before is None:
        raise ParseError("NOT_FOUND")
    store.delete_condition(cond_id)
    history.record("DEL", cond_id, before.clone())
    return ["OK DEL %s" % cond_id]


def analyze(store, history, args):
    """Build a case, rank candidates, and commit the generated case."""
    if len(args) != 2:
        raise ParseError("SYNTAX")
    patient = parse_case_id(args[0])
    symptoms = parse_csv(args[1])
    ranked = rank_conditions(store, symptoms)
    case_id = store.next_case_id()
    matches = []
    for entry in ranked:
        matches.append((entry["condition"].cond_id, entry["match"]))
    case = Case(case_id, patient, symptoms, matches)
    store.add_case(case)
    history.record("ANALYZE", case_id)
    lines = ["CASE %s %s %d" % (case_id, patient, len(symptoms))]
    if not ranked:
        lines.append("NONE")
    for entry in ranked:
        condition = entry["condition"]
        lines.append("MATCH %s %s %d %d %d" % (
            condition.cond_id,
            condition.name,
            entry["match"],
            condition.severity,
            condition.cost,
        ))
    return lines
