import parser
import query


def collect_durations(videos):
    durations = []
    for video in videos:
        for seg in video.segs:
            durations.append(seg.end - seg.start)
    durations.sort()
    return durations


def integer_mean(total, count):
    if count <= 0:
        return 0
    return total // count


def lower_median(durations):
    n = len(durations)
    if n == 0:
        return 0
    return durations[(n - 1) // 2]


def max_count(segments):
    best = 0
    for seg in segments:
        if seg.count > best:
            best = seg.count
    return best


def summarize(videos):
    segs = 0
    objects = 0
    total_dur = 0
    all_segs = []
    for video in videos:
        for seg in video.segs:
            segs = segs + 1
            objects = objects + seg.count
            total_dur = total_dur + (seg.end - seg.start)
            all_segs.append(seg)
    durations = collect_durations(videos)
    mean_dur = integer_mean(total_dur, segs)
    med_dur = lower_median(durations)
    biggest = max_count(all_segs)
    return (len(videos), segs, objects, mean_dur, med_dur, biggest)


def format_stats(values):
    return ("STATS " + str(values[0]) + " " + str(values[1]) + " " + str(values[2])
            + " " + str(values[3]) + " " + str(values[4]) + " " + str(values[5]))


def handle_stats(st, tokens):
    if len(tokens) != 2:
        return "ERR ARGS"
    scope = parser.parse_scope(tokens[1])
    if scope is None:
        return "ERR ARGS"
    if scope == "ALL":
        videos = list(st.videos.values())
    else:
        video = st.find(scope)
        if video is None:
            return "ERR NO_VID"
        videos = [video]
    return format_stats(summarize(videos))


def stats_for_kind(st, kind):
    videos = query.select_by_predicate(st.videos.values(), lambda v: v.kind == kind)
    return summarize(videos)
