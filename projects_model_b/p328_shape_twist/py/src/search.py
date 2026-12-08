"""Predicate filtering, occupancy scans and deterministic multi-key ordering."""

def sort_shapes(shapes):
    """Order pieces by identifier, the canonical tie-breaker."""
    return sorted(shapes, key=lambda shape: shape["id"])


def collect_cells(shapes):
    """Scan all piece cells and return a set of occupied coordinates."""
    occupied = set()
    for shape in shapes:
        for cell in shape["cells"]:
            occupied.add(cell)
    return occupied


def filter_by_kind(shapes, kind):
    return [shape for shape in shapes if shape["kind"] == kind]


def rank_by_size(shapes, limit):
    ordered = sorted(shapes, key=lambda shape: (-shape["n"], shape["id"]))
    return ordered[:limit]


def scan_silhouette(mask):
    cells = []
    for y, row in enumerate(mask):
        for x, value in enumerate(row):
            if value:
                cells.append((x, y))
    return cells
