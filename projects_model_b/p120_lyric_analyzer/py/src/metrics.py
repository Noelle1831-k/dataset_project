"""Integer-only lyric statistics and canonical renderers."""

POSITIVE = {"love", "hope", "light", "dream", "smile", "joy", "free", "rise",
            "shine", "good", "peace", "sun", "warm", "home"}
NEGATIVE = {"rain", "pain", "cry", "dark", "lost", "fear", "break", "cold",
            "alone", "hate", "fall", "tears", "shadow", "storm"}


def rhyme_key(word):
    """Use the last two letters as a simple deterministic rhyme tail."""
    return word[-2:] if len(word) >= 2 else word


def calculate(song):
    """Compute the complete exact-integer analysis bundle."""
    words = song.words()
    total = len(words)
    unique = len(set(words))
    chars = 0
    for word in words:
        chars += len(word)
    positive = 0
    negative = 0
    for word in words:
        if word in POSITIVE:
            positive += 1
        elif word in NEGATIVE:
            negative += 1
    difference = abs(positive - negative)
    direction = 0
    if positive > negative:
        direction = 1
    elif negative > positive:
        direction = -1
    adjustment = difference * 100 // total
    if adjustment > 50:
        adjustment = 50
    tone = 50 + direction * adjustment
    matches = 0
    for index in range(1, len(song.lines)):
        if rhyme_key(song.lines[index - 1][-1]) == rhyme_key(song.lines[index][-1]):
            matches += 1
    rhyme = matches * 10000 // max(1, len(song.lines) - 1)
    unique_bp = unique * 10000 // total
    repeat = (total - unique) * 10000 // total
    closeness = 100 - abs(tone - 50) * 2
    score = (unique_bp * 30 + rhyme * 20 + closeness * 20 + repeat * 30) // 100
    return {"lines": len(song.lines), "words": total, "unique": unique,
            "avg_len": chars // total, "tone": tone, "rhyme": rhyme,
            "repeat": repeat, "score": score}


def metric_value(stats, name):
    """Resolve a leaderboard metric name."""
    return stats[name]


def render_analysis(song, stats):
    """Render the two-line ANALYZE response."""
    return ["OK ANALYZE id=" + song.sid,
            "STATS lines=%d words=%d unique=%d avg_len=%d tone=%d rhyme=%d repeat=%d score=%d" %
            (stats["lines"], stats["words"], stats["unique"], stats["avg_len"],
             stats["tone"], stats["rhyme"], stats["repeat"], stats["score"])]


def render_song(song):
    """Render one compact FILTER row."""
    return "SONG id=%s title=%s genre=%s theme=%s words=%d" % (
        song.sid, song.title, song.genre, song.theme, len(song.words()))
