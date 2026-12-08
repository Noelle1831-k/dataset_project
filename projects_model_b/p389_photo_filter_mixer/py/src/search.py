"""Catalog predicates, deterministic multi-key sorting, and rendering."""

from metrics import format_filter_line, render_search_header


def matches(preset, category, minimum_bp):
    """Apply the inclusive category and strength predicates."""
    category_ok = category == "ALL" or preset.category == category
    return category_ok and preset.strength_bp >= minimum_bp


def rank_key(preset):
    """Sort strongest first, then by stable identifier."""
    return (-preset.strength_bp, preset.filter_id)


def search_presets(repository, category, minimum_bp):
    """Return a rendered search result with aggregate catalog statistics."""
    selected = [preset for preset in repository.filters.values()
                if matches(preset, category, minimum_bp)]
    selected.sort(key=rank_key)
    strengths = [preset.strength_bp for preset in selected]
    lines = [render_search_header(len(selected), strengths)]
    if not selected:
        lines.append("EMPTY")
        return lines
    for preset in selected:
        uses = repository.usage(preset.filter_id)
        lines.append(format_filter_line(preset, uses))
    return lines
