from store import LedgerStore


def list_category_items(store: LedgerStore, cat: str) -> list[str]:
    out: list[str] = []
    for exp in store.expenses:
        if exp.active and exp.category == cat:
            out.append(f"ITEM {exp.id} {exp.cents} {exp.label}")
    if not out:
        return ["EMPTY"]
    return out


def query_amount_range(store: LedgerStore, lo: int, hi: int) -> list[str]:
    count = 0
    total = 0
    lo_seen = 0
    hi_seen = 0
    for exp in store.expenses:
        if not exp.active:
            continue
        if exp.cents >= lo and exp.cents <= hi:
            if count == 0:
                lo_seen = exp.cents
                hi_seen = exp.cents
            else:
                if exp.cents < lo_seen:
                    lo_seen = exp.cents
                if exp.cents > hi_seen:
                    hi_seen = exp.cents
            count += 1
            total += exp.cents
    return [f"RANGE {count} {total} {lo_seen} {hi_seen}"]
