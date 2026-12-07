def matches_language(record, lang_filter):
    if lang_filter == "*":
        return True
    return record.lang == lang_filter


def select(store, lang_filter):
    rows = []
    for record in store.values():
        if not matches_language(record, lang_filter):
            continue
        rows.append(record)
    return rows


def count_by_language(store):
    counts = {}
    for record in store.values():
        if record.lang not in counts:
            counts[record.lang] = 0
        counts[record.lang] += 1
    return counts


def highest_loc(store, lang_filter):
    best = None
    for record in select(store, lang_filter):
        if best is None or record.loc > best.loc:
            best = record
        elif record.loc == best.loc and record.file_id < best.file_id:
            best = record
    return best


def any_flagged(store, lang_filter, evaluator):
    for record in select(store, lang_filter):
        issues = evaluator(record)[2]
        if issues > 0:
            return True
    return False
