"""Integer-only lyric statistics and canonical output formatters."""

import domain as dom

METRICS = ("words", "unique", "avg_len", "lexical", "sentiment", "rhyme",
           "repetition", "lines")
SCALE_BP = 10000


def ratio_bp(numerator, denominator):
    """Non-negative floor division of numerator*10000 by denominator."""
    if denominator <= 0:
        return 0
    return (numerator * SCALE_BP) // denominator


def sentiment_bp(song):
    """Signed basis-point sentiment, sign applied after magnitude division."""
    diff = song.pos - song.neg
    if diff == 0 or song.words <= 0:
        return 0
    magnitude = (abs(diff) * SCALE_BP) // song.words
    return magnitude if diff > 0 else -magnitude


def dominant_word(song):
    """Most frequent token; ties resolve to the smallest lexicographic word."""
    best_word = ""
    best_count = -1
    for word in sorted(song.freq.keys()):
        count = song.freq[word]
        if count > best_count:
            best_word = word
            best_count = count
    return best_word


def theme_of(song):
    top = dominant_word(song)
    if not top:
        return "GENERAL"
    for name, words in dom.THEME_WORDS:
        if top in words:
            return name
    return "GENERAL"


def compute_metrics(song):
    """All reportable aggregates for one song as plain integers."""
    unique = len(song.freq)
    peak = 0
    for count in song.freq.values():
        if count > peak:
            peak = count
    return {
        "lines": song.lines,
        "words": song.words,
        "unique": unique,
        "avg_len": ratio_bp(song.letters, song.words),
        "lexical": ratio_bp(unique, song.words),
        "sentiment": sentiment_bp(song),
        "rhyme": ratio_bp(song.rhymes, song.lines - 1),
        "repetition": ratio_bp(peak, song.words),
    }


def metric_value(song, metric):
    return compute_metrics(song)[metric]


def render_report(song):
    stats = compute_metrics(song)
    return ("REPORT %s lines=%d words=%d unique=%d avg_len_bp=%d lexical_bp=%d "
            "sentiment_bp=%d rhyme_bp=%d repetition_bp=%d theme=%s status=%s "
            "bpm=%d genre=%s" % (
                song.sid, stats["lines"], stats["words"], stats["unique"],
                stats["avg_len"], stats["lexical"], stats["sentiment"],
                stats["rhyme"], stats["repetition"], theme_of(song),
                song.status, song.bpm, song.genre))


def render_leaderboard(metric, ranked):
    """Render the header plus one RANK line per scored (value, id) pair."""
    lines = ["LEADERBOARD metric=%s count=%d" % (metric, len(ranked))]
    for index, entry in enumerate(ranked, 1):
        value, sid = entry
        lines.append("RANK %d id=%s value=%d" % (index, sid, value))
    return lines
