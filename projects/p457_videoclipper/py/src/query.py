import parser


def clip_line(clip):
    duration = clip["end"] - clip["start"]
    return "CLIP {} {} {} {} {}".format(
        clip["id"], clip["source"], clip["start"], clip["end"], duration
    )


def parse_bounds(min_text, max_text):
    low = parser.parse_int(min_text)
    high = parser.parse_int(max_text)
    if low is None or high is None:
        return None, "ERR ARG"
    if not parser.in_range(low, 0, parser.MAX_MS):
        return None, "ERR RANGE"
    if not parser.in_range(high, 0, parser.MAX_MS):
        return None, "ERR RANGE"
    if low > high:
        return None, "ERR RANGE"
    return (low, high), None


def list_clips(store, min_text, max_text):
    bounds, error = parse_bounds(min_text, max_text)
    if error is not None:
        return [error]
    low, high = bounds
    lines = []
    for clip in store.clips_in_id_order():
        duration = clip["end"] - clip["start"]
        if duration < low:
            continue
        if duration > high:
            continue
        lines.append(clip_line(clip))
    if len(lines) == 0:
        return ["NONE"]
    return lines
