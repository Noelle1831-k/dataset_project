"""Predicate filtering, multi-key ordering and bounded report queries."""
import lexer
import metrics


SCOPES = ("all", "active", "ko")
SORTS = ("id", "score", "hp")


def _select(fighters, scope):
    if scope == "all":
        return list(fighters)
    return [fighter for fighter in fighters if fighter.status == scope]


def _order(fighters, sort_key):
    if sort_key == "score":
        return sorted(fighters, key=lambda item: (-item.score, item.id))
    if sort_key == "hp":
        return sorted(fighters, key=lambda item: (-item.hp, item.id))
    return sorted(fighters, key=lambda item: item.id)


def report(registry, args):
    """Validate REPORT options and render fighters plus a summary."""
    lexer.require_keys(args, ("id", "scope", "sort", "limit"))
    scope = lexer.arg_text(args, "scope", "all")
    sort_key = lexer.arg_text(args, "sort", "id")
    if scope not in SCOPES:
        raise lexer.CommandError("BAD_ARG", "scope")
    if sort_key not in SORTS:
        raise lexer.CommandError("BAD_ARG", "sort")
    limit = lexer.arg_int(args, "limit", 1, 32, 32)
    fighters = registry.all()
    if "id" in args:
        if "scope" in args or "sort" in args or "limit" in args:
            raise lexer.CommandError("BAD_ARG", "id_combination")
        fighter_id = args["id"]
        if not lexer.valid_id(fighter_id):
            raise lexer.CommandError("BAD_ARG", "id")
        one = registry.find(fighter_id)
        if one is None:
            raise lexer.CommandError("NOT_FOUND")
        selected = [one]
        scope = "id"
    else:
        selected = _select(fighters, scope)
    selected = _order(selected, sort_key)
    summary_set = list(selected)
    shown = selected[:limit]
    lines = [f"REPORT count={len(shown)} scope={scope} sort={sort_key}"]
    lines.extend(fighter.line() for fighter in shown)
    lines.append(metrics.summary_line(summary_set))
    return lines
