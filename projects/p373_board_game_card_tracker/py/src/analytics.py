"""Integer aggregate statistics and fixed report formatting."""

from store import CONDS, SCORES, all_cards, card_value
from history import history_depth


def median_quantity(cards):
    if not cards:
        return 0
    values = sorted(card.qty for card in cards)
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def top_folder(cards):
    totals = {}
    for card in cards:
        totals[card.folder] = totals.get(card.folder, 0) + card.qty
    if not totals:
        return "-", 0
    folder = sorted(totals, key=lambda name: (-totals[name], name))[0]
    return folder, totals[folder]


def compute_stats(state):
    cards = all_cards(state)
    qty_total = sum(card.qty for card in cards)
    value_total = sum(card_value(card) for card in cards)
    available = sum(1 for card in cards if card.qty >= 2)
    folder, folder_qty = top_folder(cards)
    tags = set()
    for card in cards:
        tags.update(card.tags)
    counts = {cond: 0 for cond in CONDS}
    for card in cards:
        counts[card.cond] += 1
    average = value_total // len(cards) if cards else 0
    return {
        "cards": len(cards),
        "qty": qty_total,
        "value": value_total,
        "available": available,
        "avg_value": average,
        "median_qty": median_quantity(cards),
        "folder": folder,
        "folder_qty": folder_qty,
        "tags": len(tags),
        "undo": history_depth(state),
        "counts": counts,
    }


def format_stats(stats):
    first = (
        "STATS cards={cards} qty={qty} value={value} available={available} "
        "avg_value={avg_value} median_qty={median_qty} "
        "top_folder={folder}:{folder_qty} tags={tags} undo={undo}"
    ).format(**stats)
    second = "COND " + " ".join(
        "{}={}".format(cond, stats["counts"][cond]) for cond in CONDS
    )
    return [first, second]
