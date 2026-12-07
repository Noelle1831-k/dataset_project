"""LIST filtering, range scans and deterministic row formatting."""

import parser


def matches(video, selector, minimum):
    """Predicate shared by listing and range scans."""
    if selector != "*" and video.lang != selector:
        return False
    if video.score < minimum:
        return False
    return True


def scan_range(store, selector, minimum):
    """Collect matching assets in ascending id order."""
    found = []
    for video in store.all_videos():
        if matches(video, selector, minimum):
            found.append(video)
    return found


def segment_window(video, lo, hi):
    """Count segments fully inside [lo, hi] with a condition-driven scan."""
    total = 0
    idx = 0
    limit = len(video.segs)
    while idx < limit:
        seg = video.segs[idx]
        if seg["start"] >= lo and seg["end"] <= hi:
            total += 1
        idx += 1
    return total


def format_video(video):
    flag = "1" if video.generated else "0"
    return f"VID {video.vid} {video.lang} {video.dur} {video.seg_count()} {flag} {video.score}"


def handle_list(store, args):
    if len(args) != 2:
        return ["ERR ARG"]
    selector = parser.parse_selector(args[0])
    if selector is None:
        return ["ERR ARG"]
    minimum = parser.parse_int(args[1])
    if minimum is None:
        return ["ERR ARG"]
    if minimum < parser.BASE_MIN or minimum > parser.BASE_MAX:
        return ["ERR ARG"]
    rows = scan_range(store, selector, minimum)
    out = [f"OK LIST {len(rows)}"]
    for video in rows:
        out.append(format_video(video))
    return out
