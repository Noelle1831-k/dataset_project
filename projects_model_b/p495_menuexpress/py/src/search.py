"""Predicate filtering, stable multi-key sorting, and top-K menu scans."""
from lexer import check_schema, parse_enum, parse_id, parse_int

from domain import MODES, SORTS, STATUSES


def parse_criteria(pairs):
    """Decode and validate optional SEARCH predicates."""
    err = check_schema(pairs, (), ("r", "mode", "status", "min_total",
                                   "max_total", "sort", "limit"))
    if err:
        return None, err
    criteria = {"r": None, "mode": None, "status": None,
                "min_total": 0, "max_total": 100000000, "sort": "id", "limit": 20}
    if "r" in pairs:
        criteria["r"], err = parse_id(pairs["r"])
        if err:
            return None, err
    if "mode" in pairs:
        criteria["mode"], err = parse_enum(pairs["mode"], MODES)
        if err:
            return None, err
    if "status" in pairs:
        criteria["status"], err = parse_enum(pairs["status"], STATUSES)
        if err:
            return None, err
    if "min_total" in pairs:
        criteria["min_total"], err = parse_int(pairs["min_total"], 0, 100000000)
        if err:
            return None, err
    if "max_total" in pairs:
        criteria["max_total"], err = parse_int(pairs["max_total"], 0, 100000000)
        if err:
            return None, err
    if "sort" in pairs:
        criteria["sort"], err = parse_enum(pairs["sort"], SORTS)
        if err:
            return None, err
    if "limit" in pairs:
        criteria["limit"], err = parse_int(pairs["limit"], 1, 50)
        if err:
            return None, err
    if criteria["min_total"] > criteria["max_total"]:
        return None, "ARG"
    return criteria, None


def predicate(menu, criteria):
    """Evaluate all inclusive filters for one menu."""
    if criteria["r"] is not None and menu.rid != criteria["r"]:
        return False
    if criteria["mode"] is not None and menu.mode != criteria["mode"]:
        return False
    if criteria["status"] is not None and menu.status != criteria["status"]:
        return False
    if menu.total_cents < criteria["min_total"] or menu.total_cents > criteria["max_total"]:
        return False
    return True


def sort_key(menu, mode):
    """Return a deterministic ascending key with menu id as the tie-breaker."""
    if mode == "total":
        return menu.total_cents, menu.mid
    if mode == "eta":
        return menu.eta_min, menu.mid
    return (menu.mid,)


def search_command(repository, pairs):
    """Execute SEARCH and return protocol output lines."""
    criteria, err = parse_criteria(pairs)
    if err:
        return ["ERR " + err]
    matched = [menu for menu in repository.all_menus()
               if predicate(menu, criteria)]
    matched.sort(key=lambda menu: sort_key(menu, criteria["sort"]))
    shown = matched[:criteria["limit"]]
    lines = ["OK SEARCH matched=%d shown=%d" % (len(matched), len(shown))]
    for menu in shown:
        lines.append("ROW m=%s r=%s total_cents=%d eta_min=%d status=%s"
                     % (menu.mid, menu.rid, menu.total_cents,
                        menu.eta_min, menu.status))
    return lines
