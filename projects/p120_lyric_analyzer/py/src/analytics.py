"""Aggregate lyric statistics, sentiment, and rhyme scheme."""

from ranking import collect, total_words, top_words

POSITIVE = {"love", "joy", "hope", "light", "smile", "dream", "happy", "shine",
            "heart", "free", "strong", "rise", "sun", "gold", "sweet", "good"}
NEGATIVE = {"cry", "pain", "fear", "hate", "dark", "lost", "lonely", "break",
            "tears", "cold", "fall", "sad", "hurt", "empty", "shadow", "death"}


def median_length(song):
    lengths = []
    for line in song.lines:
        lengths.append(len(line.split()))
    if not lengths:
        return 0
    lengths.sort()
    middle = len(lengths) // 2
    if len(lengths) % 2 == 1:
        return lengths[middle]
    return (lengths[middle - 1] + lengths[middle]) // 2


def score_sentiment(song):
    score = 0
    for line in song.lines:
        for word in line.split():
            if word in POSITIVE:
                score += 1
            elif word in NEGATIVE:
                score -= 1
    return score


def scheme_label(index):
    if index < 26:
        return chr(65 + index)
    if index < 52:
        return chr(97 + index - 26)
    return "#"


def rhyme_scheme(song):
    known = {}
    labels = []
    for line in song.lines:
        last = line.split()[-1]
        key = last[-2:] if len(last) >= 2 else last
        if key not in known:
            known[key] = len(known)
        labels.append(scheme_label(known[key]))
    if not labels:
        return "-"
    return "".join(labels)


def build_report(song, limit):
    count = len(song.lines)
    total = total_words(song)
    unique = len(collect(song))
    average = total // count if count else 0
    sentiment = score_sentiment(song)
    tone = "positive" if sentiment > 0 else ("negative" if sentiment < 0 else "neutral")
    ranked = top_words(song, limit)
    longest = 0
    for line in song.lines:
        length = len(line.split())
        if length > longest:
            longest = length
    out = ["REPORT " + song.song_id, "LINES " + str(count), "WORDS " + str(total),
           "UNIQUE " + str(unique), "AVG " + str(average),
           "MEDIAN " + str(median_length(song)), "LONGEST " + str(longest),
           "SENTIMENT " + str(sentiment), "TONE " + tone,
           "RHYME " + rhyme_scheme(song), "TOP " + str(len(ranked))]
    position = 1
    for word, frequency in ranked:
        out.append("WORD " + str(position) + " " + word + " " + str(frequency))
        position += 1
    out.append("END")
    return out
