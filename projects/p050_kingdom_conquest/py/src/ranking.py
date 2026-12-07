"""Deterministic target ranking by value score with id tie-break."""


def target_score(target):
    return target["loot"] * 100 // (target["defense"] + 1)


def collect(kingdom):
    rows = []
    for target in kingdom.targets:
        if target["conquered"]:
            continue
        rows.append({
            "id": target["id"],
            "name": target["name"],
            "score": target_score(target),
            "loot": target["loot"],
            "defense": target["defense"],
        })
    return rows


def sort_rows(rows):
    ordered = sorted(rows, key=lambda row: (-row["score"], row["id"]))
    return ordered


def rank(kingdom, limit):
    rows = sort_rows(collect(kingdom))
    lines = []
    position = 1
    for row in rows:
        if position > limit:
            break
        lines.append("RANK %d id=%d name=%s score=%d loot=%d defense=%d" % (
            position, row["id"], row["name"], row["score"], row["loot"], row["defense"]))
        position += 1
    if not lines:
        return ["RANK EMPTY"]
    return lines
