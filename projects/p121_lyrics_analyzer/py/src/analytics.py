"""Integer-only lyric analytics: frequency, sentiment, theme and rhyme."""

POSITIVE = frozenset(
    "love light sun gold heart dream free fire rise home sing grace hope warm "
    "bright sweet shine alive young true".split()
)
NEGATIVE = frozenset(
    "cold dark rain pain tear lost dead fear break alone shadow fall scream hate "
    "grey empty ghost blade burn torn".split()
)


def word_counts(song):
    counts = {}
    for line in song.lines:
        for word in line:
            counts[word] = counts.get(word, 0) + 1
    return counts


def letter_count(word):
    total = 0
    for ch in word:
        if "a" <= ch <= "z":
            total += 1
    return total


def sentiment(song):
    score = 0
    for word in song.flat_words():
        if word in POSITIVE:
            score += 2
        elif word in NEGATIVE:
            score -= 2
    return score


def theme(song):
    pos = 0
    neg = 0
    for word in song.flat_words():
        if word in POSITIVE:
            pos += 1
        elif word in NEGATIVE:
            neg += 1
    if pos > neg:
        return "HOPE"
    if neg > pos:
        return "MELANCHOLY"
    if pos > 0:
        return "BALANCE"
    return "NEUTRAL"


def rhyme_key(word):
    letters = ""
    for ch in word:
        if "a" <= ch <= "z":
            letters += ch
    if len(letters) >= 2:
        return letters[-2:]
    return letters


def rhyme_scheme(song):
    labels = {}
    scheme = []
    next_code = 0
    for line in song.lines:
        if len(line) == 0:
            continue
        key = rhyme_key(line[-1])
        if key not in labels:
            labels[key] = chr(ord("A") + (next_code % 26))
            next_code += 1
        scheme.append(labels[key])
        if len(scheme) >= 24:
            break
    return "".join(scheme)


def longest_word(song):
    best = ""
    best_len = -1
    for word in song.flat_words():
        size = letter_count(word)
        if size > best_len or (size == best_len and (best == "" or word < best)):
            best = word
            best_len = size
    return best


def top_words(song, limit):
    counts = word_counts(song)
    pairs = []
    for word, count in counts.items():
        pairs.append((word, count))
    pairs.sort(key=lambda pair: (-pair[1], pair[0]))
    if limit < len(pairs):
        return pairs[:limit]
    return pairs


def stats_line(song):
    words = song.words()
    uniq = len(word_counts(song))
    letters = song.letters()
    avg = 0
    if words > 0:
        avg = letters * 100 // words
    tops = top_words(song, 1)
    top = "-"
    if tops:
        top = tops[0][0]
    return "STAT %s words=%d lines=%d uniq=%d avg=%d longest=%s top=%s sent=%d theme=%s rhyme=%s" % (
        song.sid,
        words,
        len(song.lines),
        uniq,
        avg,
        longest_word(song),
        top,
        sentiment(song),
        theme(song),
        rhyme_scheme(song),
    )
