def matches(item, type_filter, category, start_date, end_date):
    if type_filter != "A" and item["type"] != type_filter:
        return False
    if category is not None and item["category"] != category:
        return False
    if item["date"] < start_date or item["date"] > end_date:
        return False
    return True


def scan_range(store, type_filter, category, start_date, end_date):
    selected = []
    for ident in sorted(store.items):
        item = store.items[ident]
        if matches(item, type_filter, category, start_date, end_date):
            selected.append(store.clone_item(item))
    return selected


def order_key(item):
    return (item["date"], item["id"])


def ordered_selection(store, type_filter, category, start_date, end_date):
    selected = scan_range(store, type_filter, category, start_date, end_date)
    selected.sort(key=order_key)
    return selected


def count_selection(store, type_filter, category, start_date, end_date):
    count = 0
    for item in store.items.values():
        if matches(item, type_filter, category, start_date, end_date):
            count += 1
    return count


def first_in_range(store, start_date, end_date):
    best = None
    for ident in sorted(store.items):
        item = store.items[ident]
        if item["date"] >= start_date and item["date"] <= end_date:
            if best is None or item["date"] < best["date"]:
                best = store.clone_item(item)
    return best


def collect_expenses(store):
    values = []
    for item in store.items.values():
        if item["type"] == "E":
            values.append(item["amount"])
    return values
