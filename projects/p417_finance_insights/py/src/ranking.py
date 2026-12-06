def new_stat(category):
    return {
        "category": category,
        "income": 0,
        "expense": 0,
        "net": 0,
        "count": 0,
    }


def build_categories(store):
    table = {}
    for item in store.items.values():
        name = item["category"]
        if name not in table:
            table[name] = new_stat(name)
        row = table[name]
        if item["type"] == "I":
            row["income"] += item["amount"]
        else:
            row["expense"] += item["amount"]
        row["count"] += 1
    for row in table.values():
        row["net"] = row["income"] - row["expense"]
    return table


def rank_key(row):
    return (-row["net"], row["category"])


def sort_categories(rows):
    return sorted(rows, key=rank_key)


def top_categories(store, limit):
    table = build_categories(store)
    rows = []
    for name in table:
        rows.append(table[name])
    rows = sort_categories(rows)
    if limit < len(rows):
        return rows[:limit]
    return rows


def best_category(store):
    rows = top_categories(store, 1)
    if len(rows) == 0:
        return None
    return rows[0]
