"""Canonical-token command router and stdin/stdout CLI loop."""

import sys

from domain import build_image
from journal import JournalLog
from lexer import parse_int, split_tokens, valid_id
from metrics import format_inspect
from ops import apply_mode
from registry import Registry
from search import METRICS, ORDERS, rank_images, format_rows


def error(code):
    """Return a protocol error line."""
    return "ERR " + code


def handle_create(tokens, registry, journal):
    """Create a deterministic canvas and reject duplicate identifiers."""
    if len(tokens) != 5 or not valid_id(tokens[1]):
        return [error("SYNTAX")]
    width = parse_int(tokens[2], 1, 64)
    height = parse_int(tokens[3], 1, 64)
    seed = parse_int(tokens[4], 0, 64)
    if width is None or height is None or seed is None:
        return [error("BAD_ARG")]
    if registry.has(tokens[1]):
        return [error("EXISTS")]
    try:
        image = build_image(tokens[1], width, height, seed)
    except ValueError:
        return [error("BAD_ARG")]
    registry.add(image)
    return ["OK CREATE {} {} {}".format(image.id, image.w, image.h)]


def handle_apply(tokens, registry, journal):
    """Validate a transform, journal the old state and replace the image."""
    if len(tokens) < 4 or not valid_id(tokens[1]):
        return [error("SYNTAX")]
    image = registry.get(tokens[1])
    if image is None:
        return [error("NOT_FOUND")]
    mode = tokens[2]
    if mode == "adjust" and len(tokens) == 5:
        brightness = parse_int(tokens[3], -100, 100)
        contrast = parse_int(tokens[4], -100, 100)
        if brightness is None or contrast is None:
            return [error("BAD_ARG")]
        args = [brightness, contrast]
    elif mode == "filter" and len(tokens) == 4:
        if tokens[3] not in ("invert", "solarize", "posterize", "threshold"):
            return [error("BAD_ARG")]
        args = [tokens[3]]
    elif mode == "crop" and len(tokens) == 7:
        values = [parse_int(text, 0, 64) for text in tokens[3:]]
        if any(value is None for value in values):
            return [error("BAD_ARG")]
        x, y, width, height = values
        if width < 1 or height < 1 or x + width > image.w or y + height > image.h:
            return [error("BAD_ARG")]
        args = values
    elif mode == "resize" and len(tokens) == 5:
        width = parse_int(tokens[3], 1, 64)
        height = parse_int(tokens[4], 1, 64)
        if width is None or height is None:
            return [error("BAD_ARG")]
        args = [width, height]
    else:
        return [error("SYNTAX")]
    journal.record(image)
    try:
        updated = apply_mode(image, mode, args)
    except ValueError:
        return [error("BAD_ARG")]
    registry.put(updated)
    from domain import pixel_checksum
    return ["OK APPLY {} {} {} {} {}".format(
        updated.id, mode, updated.w, updated.h, pixel_checksum(updated))]


def handle_inspect(tokens, registry):
    """Report one image's tonal statistics."""
    if len(tokens) != 2 or not valid_id(tokens[1]):
        return [error("SYNTAX")]
    image = registry.get(tokens[1])
    if image is None:
        return [error("NOT_FOUND")]
    return [format_inspect(image)]


def handle_rank(tokens, registry):
    """Filter by width and emit a deterministic top-K leaderboard."""
    if len(tokens) not in (4, 6):
        return [error("SYNTAX")]
    metric, order = tokens[1], tokens[2]
    top = parse_int(tokens[3], 1, 64)
    if metric not in METRICS or order not in ORDERS or top is None:
        return [error("BAD_ARG")]
    min_width, max_width = 0, 64
    if len(tokens) == 6:
        low = parse_int(tokens[4], 0, 64)
        high = parse_int(tokens[5], 0, 64)
        if low is None or high is None or low > high:
            return [error("BAD_ARG")]
        min_width, max_width = low, high
    images = registry.all_images()
    if not images:
        return [error("EMPTY")]
    selected = rank_images(images, metric, order, top, min_width, max_width)
    if not selected:
        return [error("EMPTY")]
    lines = ["OK RANK {} {} {} {}".format(metric, order, len(selected), len(selected))]
    return lines + list(format_rows(selected, metric))


def handle_rollback(tokens, registry, journal):
    """Restore a prior snapshot and discard newer history."""
    if len(tokens) != 3 or not valid_id(tokens[1]):
        return [error("SYNTAX")]
    image = registry.get(tokens[1])
    if image is None:
        return [error("NOT_FOUND")]
    steps = parse_int(tokens[2], 1, 64)
    if steps is None:
        return [error("BAD_ARG")]
    snapshot = journal.take(tokens[1], steps)
    if snapshot is None:
        return [error("HISTORY")]
    registry.put(snapshot)
    return ["OK ROLLBACK {} {} {}".format(snapshot.id, steps, journal.depth(snapshot.id))]


def main():
    """Read protocol lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        tokens = split_tokens(line)
        command = tokens[0]
        if command in ("EXIT", "QUIT"):
            return
        if command == "CREATE":
            lines = handle_create(tokens, registry, journal)
        elif command == "APPLY":
            lines = handle_apply(tokens, registry, journal)
        elif command == "INSPECT":
            lines = handle_inspect(tokens, registry)
        elif command == "RANK":
            lines = handle_rank(tokens, registry)
        elif command == "ROLLBACK":
            lines = handle_rollback(tokens, registry, journal)
        else:
            lines = [error("SYNTAX")]
        for line_out in lines:
            print(line_out)


if __name__ == "__main__":
    main()
