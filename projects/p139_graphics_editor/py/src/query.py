"""Filtering, prefix scans and listing predicates for the editor."""

from store import prefix_match


def normalize_tag(tag):
    """A lone dash means 'any tag' and is kept as the wildcard marker."""
    if tag is None or tag == "":
        return "-"
    return tag


def tag_ok(layer, tag):
    """Wildcard match or exact tag equality."""
    if tag == "-":
        return True
    return layer.tag == tag


def prefix_ok(layer, prefix, field):
    """Test a literal prefix against a layer field."""
    if field == "id":
        return prefix_match(layer.id, prefix)
    return prefix_match(layer.tag, prefix)


def select(store, tag, prefix):
    """Collect layers matching tag and id-prefix predicates."""
    tag = normalize_tag(tag)
    out = []
    for layer in store.sorted_all():
        if not tag_ok(layer, tag):
            continue
        if not prefix_match(layer.id, prefix):
            continue
        out.append(layer)
    return out


def select_by_area(store, min_area, max_area):
    """Range scan over the pixel area, inclusive on both bounds."""
    out = []
    for layer in store.sorted_all():
        area = layer.w * layer.h
        if area < min_area:
            continue
        if area > max_area:
            continue
        out.append(layer)
    return out


def select_flagged(store, min_rev):
    """Select layers whose revision counter reached the threshold."""
    out = []
    count = 0
    for layer in store.all():
        count += 1
        if layer.rev < min_rev:
            continue
        out.append(layer)
    return out, count


def row_fields(layer):
    """Compact QUERY row used by the listing printer."""
    return [layer.id, str(layer.w), str(layer.h), str(layer.pixels), str(layer.rev), layer.tag]


def full_fields(layer):
    """Expanded SHOW row including transform metadata."""
    return [
        layer.id, str(layer.w), str(layer.h), str(layer.bright), str(layer.contrast),
        str(layer.pixels), str(layer.rev), layer.parent, layer.tag, str(layer.font),
        layer.shape, str(layer.angle),
    ]


def find_duplicates(store):
    """Count ids sharing an identical dimensions-and-tag signature."""
    seen = {}
    dup = 0
    for layer in store.all():
        key = (layer.w, layer.h, layer.tag)
        if key in seen:
            dup += 1
        else:
            seen[key] = layer.id
    return dup
