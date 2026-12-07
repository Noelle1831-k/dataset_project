"""NotebookMind predicate filtering, multi-key ordering and top-K ladders."""
from domain import COLORS, TOOLS
from lexer import (BOARD_K_MAX, LIMIT_MAX, LIMIT_MIN, WEIGHT_MAX, WEIGHT_MIN, gather,
                   in_range, parse_int, valid_id, valid_label)
from metrics import format_board, format_find, rollup
from registry import err_line

SORT_KEYS = ("weight", "id", "label", "seq")
DIRECTIONS = ("asc", "desc")
FIND_LIMIT_DEFAULT = 10
BOARD_WIDTH_DEFAULT = 5


def decode(fields, required, optional=()):
    """Validate a field set without touching engine state."""
    data = gather(fields, set(required) | set(optional))
    if data is None:
        return None, err_line("SYNTAX")
    for key in required:
        if key not in data:
            return None, err_line("ARG")
    return data, None


def order_ideas(rows, sort_key, descending):
    """Stable two-pass ordering: primary key direction, ties by ascending id."""
    rows.sort(key=lambda idea: idea.idea_id)
    if sort_key == "id":
        rows.sort(key=lambda idea: idea.idea_id, reverse=descending)
    elif sort_key == "label":
        rows.sort(key=lambda idea: idea.label, reverse=descending)
    elif sort_key == "seq":
        rows.sort(key=lambda idea: idea.seq, reverse=descending)
    else:
        rows.sort(key=lambda idea: idea.weight, reverse=descending)
    return rows


def run_find(registry, fields):
    """Filter, order and truncate the idea nodes of one notebook."""
    data, err = decode(fields, ("nb",), ("page", "tool", "color", "label", "min", "max",
                                        "sort", "dir", "limit"))
    if err is not None:
        return [err]
    nb_id = data["nb"]
    if not valid_id(nb_id):
        return [err_line("ARG")]
    if registry.notebook(nb_id) is None:
        return [err_line("NOTFOUND", "id=" + nb_id)]
    if "page" in data:
        if not valid_id(data["page"]):
            return [err_line("ARG")]
        page = registry.page(data["page"])
        if page is None or page.nb_id != nb_id:
            return [err_line("NOTFOUND", "id=" + data["page"])]
    if "tool" in data and data["tool"] not in TOOLS:
        return [err_line("TOOL", "tool=" + data["tool"])]
    if "color" in data and data["color"] not in COLORS:
        return [err_line("COLOR", "color=" + data["color"])]
    if "label" in data and not valid_label(data["label"]):
        return [err_line("ARG")]
    low = parse_int(data["min"]) if "min" in data else WEIGHT_MIN
    high = parse_int(data["max"]) if "max" in data else WEIGHT_MAX
    if not in_range(low, WEIGHT_MIN, WEIGHT_MAX) or not in_range(high, WEIGHT_MIN, WEIGHT_MAX):
        return [err_line("ARG")]
    if low > high:
        return [err_line("ARG")]
    sort_key = data.get("sort", "weight")
    if sort_key not in SORT_KEYS:
        return [err_line("ARG")]
    direction = data.get("dir", "asc")
    if direction not in DIRECTIONS:
        return [err_line("ARG")]
    limit = parse_int(data["limit"]) if "limit" in data else FIND_LIMIT_DEFAULT
    if not in_range(limit, LIMIT_MIN, LIMIT_MAX):
        return [err_line("ARG")]

    def keep(idea):
        """Layer the predicate branches with early exits."""
        if "page" in data and idea.page_id != data["page"]:
            return False
        if "tool" in data and idea.tool != data["tool"]:
            return False
        if "color" in data and idea.color != data["color"]:
            return False
        if "label" in data and idea.label != data["label"]:
            return False
        return low <= idea.weight <= high

    total = len(registry.ideas_of(nb_id))
    matched = [idea for idea in registry.ideas_of(nb_id) if keep(idea)]
    order_ideas(matched, sort_key, direction == "desc")
    shown = matched[:limit]
    return format_find(nb_id, total, len(matched), shown)


def page_ladder(registry, nb_id):
    """Per-page score ladder ordered by score desc, order asc, id asc."""
    rows = []
    for page in registry.pages_of(nb_id):
        ideas = registry.page_ideas(page.page_id)
        rows.append({"page_id": page.page_id, "score": sum(i.weight for i in ideas),
                     "count": len(ideas), "order": page.order})
    rows.sort(key=lambda row: (-row["score"], row["order"], row["page_id"]))
    return rows


def run_board(registry, fields):
    """Roll up notebook statistics and render the page leaderboard."""
    data, err = decode(fields, ("nb",), ("k",))
    if err is not None:
        return [err]
    nb_id = data["nb"]
    if not valid_id(nb_id):
        return [err_line("ARG")]
    if registry.notebook(nb_id) is None:
        return [err_line("NOTFOUND", "id=" + nb_id)]
    width = BOARD_WIDTH_DEFAULT
    if "k" in data:
        width = parse_int(data["k"])
        if not in_range(width, 1, BOARD_K_MAX):
            return [err_line("ARG")]
    weights = [idea.weight for idea in registry.ideas_of(nb_id)]
    summary = rollup(weights)
    return format_board(nb_id, page_ladder(registry, nb_id), summary, width)
