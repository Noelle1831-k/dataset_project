"""Predicate scanning, multi-key ordering, and top-K selection."""
import lexer
import metrics

FIELD_SET = {"id", "bpm", "duration", "style", "color", "zoom", "score",
             "peak", "energy", "complexity", "band", "low", "mid", "high"}
TEXT_FIELDS = {"id", "style", "color", "band"}


def parse_query(args):
    """Decode a FILTER predicate plus optional limit/sort/order modifiers."""
    if not args:
        raise lexer.DecodeError("ARG")
    field, operator, operand = lexer.parse_predicate(args[0])
    if field not in FIELD_SET:
        raise lexer.DecodeError("ARG")
    modifiers = lexer.parse_assignments(args[1:])
    if any(key not in {"limit", "sort", "order"} for key in modifiers):
        raise lexer.DecodeError("ARG")
    limit = lexer.parse_int(modifiers.get("limit", "0"), 0, 100)
    sort_field = modifiers.get("sort", "id")
    if sort_field not in FIELD_SET:
        raise lexer.DecodeError("ARG")
    order = modifiers.get("order", "asc")
    if order not in {"asc", "desc"}:
        raise lexer.DecodeError("ARG")
    if field in TEXT_FIELDS:
        if operator not in {"==", "!="}:
            raise lexer.DecodeError("ARG")
    else:
        operand = lexer.parse_int(operand, -1000000000, 1000000000)
    return {"field": field, "op": operator, "value": operand,
            "limit": limit, "sort": sort_field, "order": order}


def matches(data, field, operator, operand):
    """Evaluate one predicate against a flattened track view."""
    left = data[field]
    if operator == "==":
        return left == operand
    if operator == "!=":
        return left != operand
    if operator == "<":
        return left < operand
    if operator == "<=":
        return left <= operand
    if operator == ">":
        return left > operand
    return left >= operand


def select(repository, query):
    """Filter active tracks, perform stable multi-key sorting, apply top-K."""
    rows = [metrics.view(track) for track in repository.all_tracks()]
    chosen = [row for row in rows
              if matches(row, query["field"], query["op"], query["value"])]
    chosen.sort(key=lambda row: row["id"])
    chosen.sort(key=lambda row: row[query["sort"]],
                reverse=query["order"] == "desc")
    if query["limit"] > 0:
        chosen = chosen[:query["limit"]]
    return chosen
