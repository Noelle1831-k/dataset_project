"""Duplicate block detection, predicate filtering and ranked selection."""

from domain import DuplicateBlock


def detect_blocks(files, min_len, limit, word_of):
    """Collect maximal shared token runs over every ordered file pair."""
    blocks = []
    truncated = False
    for left in range(len(files)):
        a_name, a_ids = files[left]
        for right in range(left + 1, len(files)):
            b_name, b_ids = files[right]
            for p in range(len(a_ids)):
                for q in range(len(b_ids)):
                    if a_ids[p] != b_ids[q]:
                        continue
                    if p > 0 and q > 0 and a_ids[p - 1] == b_ids[q - 1]:
                        continue
                    run = 1
                    while (p + run < len(a_ids) and q + run < len(b_ids)
                           and a_ids[p + run] == b_ids[q + run]):
                        run += 1
                    if run < min_len:
                        continue
                    if len(blocks) >= limit:
                        truncated = True
                        continue
                    blocks.append(DuplicateBlock(
                        run, a_name, p + 1, b_name, q + 1, word_of(a_ids[p])))
    return blocks, truncated


def filter_blocks(blocks, name, min_len):
    """Select blocks touching `name` at or above the size policy."""
    chosen = [block for block in blocks
              if block.length >= min_len
              and (block.a_name == name or block.b_name == name)]
    chosen.sort(key=lambda block: block.sort_key())
    return chosen


def top_blocks(blocks, top):
    """Return the globally highest ranked blocks."""
    ordered = sorted(blocks, key=lambda block: block.sort_key())
    return ordered[:top]
