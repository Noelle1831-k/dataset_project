"""Predicate filtering and listing queries over the battlefield."""

import parser
import store


def query(world, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return ["ERR ARGS"]
    mode = tokens[1].lower()
    if mode == "sector":
        if len(tokens) != 3:
            return ["ERR ARGS"]
        sector = parser.parse_positive(tokens[2])
        if sector is None or sector > world["sectors"]:
            return ["ERR SECTOR"]
        rows = []
        for unit in world["units"]:
            if unit["status"] == store.ACTIVE and unit["sector"] == sector:
                rows.append(unit)
        rows.sort(key=lambda unit: (-unit["power"], unit["id"]))
        out = ["QUERY sector %d %d" % (sector, len(rows))]
        for unit in rows:
            out.append("Q %d %s %d" % (unit["id"], unit["name"], unit["power"]))
        return out
    if mode == "name":
        if len(tokens) != 3:
            return ["ERR ARGS"]
        prefix = tokens[2]
        rows = []
        for unit in world["units"]:
            if len(prefix) == 0 or unit["name"].startswith(prefix):
                rows.append(unit)
        rows.sort(key=lambda unit: unit["id"])
        out = ["QUERY name %s %d" % (prefix, len(rows))]
        for unit in rows:
            out.append("Q %d %s %d" % (unit["id"], unit["name"], unit["power"]))
        return out
    if mode == "status":
        if len(tokens) != 3:
            return ["ERR ARGS"]
        label = tokens[2].upper()
        if label == "ACTIVE":
            status = store.ACTIVE
        elif label == "DEFEATED":
            status = store.DEFEATED
        else:
            return ["ERR ARGS"]
        rows = []
        for unit in world["units"]:
            if unit["status"] == status:
                rows.append(unit)
        rows.sort(key=lambda unit: unit["id"])
        out = ["QUERY status %s %d" % (label, len(rows))]
        for unit in rows:
            out.append("Q %d %s %d" % (unit["id"], unit["name"], unit["power"]))
        return out
    return ["ERR QUERY"]
