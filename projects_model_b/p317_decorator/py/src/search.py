"""Predicate filtering, multi-key ordering and top-K leaderboards."""


def filter_motifs(motifs, kind, low_ink, high_ink):
    """Select motifs by kind and ink window, ordered area/ink/id."""
    selected = [
        motif for motif in motifs
        if (kind == "ANY" or motif.kind == kind)
        and low_ink <= motif.ink <= high_ink
    ]
    selected.sort(key=lambda motif: (-motif.area(), -motif.ink, motif.ident))
    return selected


def top_placements(placements, top_k):
    """Rank placements by descending scaled area with slot tie-break."""
    ranked = sorted(placements, key=lambda item: (-item.area_bps(), item.slot))
    limit = max(0, top_k)
    return ranked[:limit]


def index_by_slot(placements):
    """Build a slot -> placement map without assuming list ordering."""
    table = {}
    for placement in placements:
        table[placement.slot] = placement
    return table


def count_kind(motifs, kind):
    """Count library entries of one kind, or everything for ANY."""
    total = 0
    for motif in motifs:
        if kind == "ANY" or motif.kind == kind:
            total += 1
    return total
