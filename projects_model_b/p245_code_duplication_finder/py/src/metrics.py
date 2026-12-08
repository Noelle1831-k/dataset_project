"""Deterministic integer statistics and canonical metric formatting."""


def percentile_scaled(ordered, count):
    """Nearest-rank p95 of block lengths, scaled by 100."""
    index = (95 * count + 99) // 100 - 1
    if index < 0:
        index = 0
    if index > count - 1:
        index = count - 1
    return ordered[index] * 100


def summarize(files, blocks):
    """Build the single METRICS reply from a completed scan snapshot."""
    lengths = [block.length for block in blocks]
    total_tokens = sum(len(ids) for _, ids in files)
    dup_tokens = sum(lengths)
    rate = (dup_tokens * 10000) // total_tokens if total_tokens else 0
    rate = min(rate, 10000)
    count = len(lengths)
    if count == 0:
        mean = median = p95 = maxlen = 0
    else:
        ordered = sorted(lengths)
        mean = (dup_tokens * 100) // count
        if count % 2 == 1:
            median = ordered[count // 2] * 100
        else:
            median = (ordered[count // 2 - 1] + ordered[count // 2]) * 100 // 2
        p95 = percentile_scaled(ordered, count)
        maxlen = ordered[-1]
    hit = set()
    for block in blocks:
        hit.add(block.a_name)
        hit.add(block.b_name)
    return ["OK METRICS files={} tokens={} blocks={} dup_tokens={} rate={} "
            "mean={} median={} p95={} maxlen={} files_hit={}".format(
                len(files), total_tokens, count, dup_tokens, rate, mean,
                median, p95, maxlen, len(hit))]
