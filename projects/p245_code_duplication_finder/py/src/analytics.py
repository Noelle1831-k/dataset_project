"""Project-wide aggregate statistics and clone counts."""

import ranking
import store


def stats_lines(store_state):
    blocks = store.blocks_by_id(store_state)
    count = len(blocks)
    if count == 0:
        print("STATS blocks=0 files=0 tokens=0 avg_tokens=0 avg_line=0 max_tokens=0 exact_pairs=0 near_pairs=0")
        print("END 1")
        return
    total_tokens = 0
    total_line = 0
    max_tokens = 0
    files = set()
    for block in blocks:
        size = len(block["tokens"])
        total_tokens += size
        total_line += block["line"]
        if size > max_tokens:
            max_tokens = size
        files.add(block["file"])
    exact_pairs = 0
    near_pairs = 0
    for i in range(count):
        for j in range(i + 1, count):
            left = blocks[i]["tokens"]
            right = blocks[j]["tokens"]
            if left == right:
                exact_pairs += 1
            score, _, _ = ranking.similarity(left, right)
            if score >= ranking.NEAR_BP:
                near_pairs += 1
    avg_tokens = total_tokens // count
    avg_line = total_line // count
    print(
        "STATS blocks={} files={} tokens={} avg_tokens={} avg_line={} max_tokens={} exact_pairs={} near_pairs={}".format(
            count,
            len(files),
            total_tokens,
            avg_tokens,
            avg_line,
            max_tokens,
            exact_pairs,
            near_pairs,
        )
    )
    print("END 1")
