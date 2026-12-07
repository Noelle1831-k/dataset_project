"""Filtered project listing and block report formatting."""

import store


def matches(block, prefix, min_line, max_line):
    if block["line"] < min_line or block["line"] > max_line:
        return False
    if prefix != "*" and not block["file"].startswith(prefix):
        return False
    return True


def format_block(block):
    snippet = ",".join(block["tokens"])
    return "BLOCK {} {} {} {} {}".format(
        block["id"], block["file"], block["line"], len(block["tokens"]), snippet
    )


def list_blocks(store_state, prefix, min_line, max_line):
    chosen = []
    for block in store.blocks_by_id(store_state):
        if matches(block, prefix, min_line, max_line):
            chosen.append(block)
    chosen.sort(key=lambda item: (item["line"], item["file"], item["id"]))
    lines = [format_block(block) for block in chosen]
    lines.append("END {}".format(len(chosen)))
    return lines
