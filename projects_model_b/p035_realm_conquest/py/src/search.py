"""Predicate filtering, multi-key sorting, and bounded army scans."""

import lexer


class ArmySearch:
    """Query service over the registry's army index."""

    def __init__(self, registry):
        self.registry = registry

    def select(self, args):
        """Validate query arguments, scan armies, and render bounded rows."""
        allowed = {"army", "realm", "terrain", "status", "min_troops",
                   "sort", "limit"}
        if not lexer.accepts(args, allowed, set()):
            return "ERR BAD_ARGS"
        ident = lexer.parse_name(args["army"]) if "army" in args else None
        realm = lexer.parse_name(args["realm"]) if "realm" in args else None
        terrain = (lexer.parse_terrain(args["terrain"])
                   if "terrain" in args else None)
        status = (lexer.parse_status(args["status"])
                  if "status" in args else None)
        minimum = (lexer.parse_int(args["min_troops"])
                   if "min_troops" in args else 0)
        sort_key = lexer.parse_sort(args["sort"]) if "sort" in args else "id"
        limit = lexer.parse_int(args["limit"]) if "limit" in args else 10
        if "army" in args and ident is None:
            return "ERR BAD_ARGS"
        if "realm" in args and realm is None:
            return "ERR BAD_ARGS"
        if "terrain" in args and terrain is None:
            return "ERR BAD_ARGS"
        if "status" in args and status is None:
            return "ERR BAD_ARGS"
        if minimum is None or sort_key is None or limit is None:
            return "ERR BAD_ARGS"
        if limit < 1 or limit > 100:
            return "ERR BAD_ARGS"
        matches = []
        for army in self.registry.armies.values():
            if ident is not None and army.ident != ident:
                continue
            if realm is not None and army.realm != realm:
                continue
            if terrain is not None and army.terrain != terrain:
                continue
            if status is not None and army.status != status:
                continue
            if army.troops < minimum:
                continue
            matches.append(army)
        if sort_key == "troops":
            matches.sort(key=lambda army: (-army.troops, army.ident))
        elif sort_key == "terrain":
            matches.sort(key=lambda army: (army.terrain, army.ident))
        elif sort_key == "realm":
            matches.sort(key=lambda army: (army.realm, army.ident))
        else:
            matches.sort(key=lambda army: army.ident)
        count = len(matches)
        shown = matches[:limit]
        rows = ";".join("%s:%s:%d:%s:%s" %
                        (army.ident, army.realm, army.troops,
                         army.terrain, army.status) for army in shown)
        return "OK FILTER count=%d rows=%s" % (count, rows or "-")
