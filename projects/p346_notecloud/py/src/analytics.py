"""Integer aggregate statistics and tag dominance reporting."""

from parser import tag_text


def dominant_tag(notes):
    counts = {}
    for note in notes:
        for tag in note.tags:
            counts[tag] = counts.get(tag, 0) + 1
    best = "-"
    best_count = 0
    for tag, count in counts.items():
        if count > best_count or (count == best_count and tag < best):
            best = tag
            best_count = count
    return best, best_count


def score_median(scores, count):
    if count == 0:
        return 0
    scores.sort()
    return scores[(count - 1) // 2]


def cmd_stats(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    notes = state.alive_notes()
    count = len(notes)
    total_bytes = 0
    tag_total = 0
    scores = []
    for note in notes:
        total_bytes += note.body_len
        tag_total += len(note.tags)
        scores.append(note.score)
    mean = total_bytes // count if count > 0 else 0
    median = score_median(scores, count)
    top_tag, top_count = dominant_tag(notes)
    return ["STATS nb=%d notes=%d bytes=%d mean=%d median=%d tags=%d top=%s topn=%d rev=%d"
            % (len(state.notebooks), count, total_bytes, mean, median, tag_total,
               tag_text([top_tag]) if top_tag != "-" else "-", top_count, state.rev)]
