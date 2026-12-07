"""Caption wrapping, confidence scoring and deterministic TOP-K ranking."""

import parser

CHARS_PER_SEC = 18
FIT_FULL = 10000
TOP_LIMIT = 50


def char_budget(ms):
    return (ms * CHARS_PER_SEC) // 1000


def wrap_words(text, budget):
    """Greedy word wrap; an over-long word still occupies its own line."""
    width = budget if budget > 0 else 1
    words = text.split()
    lines = []
    current = ""
    for word in words:
        if not current:
            current = word
            continue
        if len(current) + 1 + len(word) <= width:
            current = current + " " + word
        else:
            lines.append(current)
            current = word
    if current:
        lines.append(current)
    return lines


def segment_confidence(base, chars, budget):
    """Clarity weighted by how well the text fits the timing budget."""
    if chars <= budget:
        fit = FIT_FULL
    else:
        fit = (budget * FIT_FULL) // chars
    return (base * fit) // FIT_FULL


def build_captions(video):
    """Return (cues, score, lineCount) for one locked-back asset."""
    cues = []
    conf_sum = 0
    line_total = 0
    index = 0
    for seg in video.sorted_segs():
        index += 1
        span = seg["end"] - seg["start"]
        budget = char_budget(span)
        chars = len(seg["text"])
        conf_sum += segment_confidence(video.base, chars, budget)
        wrapped = wrap_words(seg["text"], budget)
        for number, line in enumerate(wrapped, 1):
            cues.append(
                {
                    "seg": index,
                    "start": seg["start"],
                    "end": seg["end"],
                    "line": number,
                    "text": line,
                }
            )
            line_total += 1
    score = conf_sum // len(video.segs)
    return cues, score, line_total


def rank_videos(store, k):
    """Score desc, then wrapped line count desc, then id asc."""
    pool = [video for video in store.all_videos() if video.generated]
    pool.sort(key=lambda video: (-video.score, -video.lines, video.vid))
    return pool[:k]


def handle_top(store, args):
    if len(args) != 1:
        return ["ERR ARG"]
    k = parser.parse_int(args[0])
    if k is None or k < 1 or k > TOP_LIMIT:
        return ["ERR ARG"]
    ranked = rank_videos(store, k)
    out = [f"OK TOP {len(ranked)}"]
    position = 0
    for video in ranked:
        position += 1
        out.append(f"RANK {position} {video.vid} {video.score} {video.lines}")
    return out
