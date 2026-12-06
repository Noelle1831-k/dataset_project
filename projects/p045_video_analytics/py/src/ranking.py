import parser


def rank_key(video):
    return (-video.total_objects(), -video.segment_count(), video.duration, video.vid)


def select_videos(videos, kind):
    picked = []
    for video in videos:
        if kind == "ALL" or video.kind == kind:
            picked.append(video)
    return picked


def order_videos(videos):
    ordered = list(videos)
    ordered.sort(key=rank_key)
    return ordered


def rank_lines(ordered, k):
    lines = []
    count = 0
    for video in ordered:
        if count >= k:
            break
        lines.append("RANK " + video.vid + " " + str(video.total_objects()) + " "
                     + str(video.segment_count()) + " " + str(video.duration))
        count = count + 1
    lines.append("END " + str(count))
    return lines


def top_videos(st, kind, k):
    videos = select_videos(st.videos.values(), kind)
    return order_videos(videos)[:k]


def handle_rank(st, tokens):
    if len(tokens) != 3:
        return "ERR ARGS"
    kind = parser.parse_kind(tokens[1])
    if tokens[1] == "ALL":
        kind = "ALL"
    if kind is None:
        return "ERR ARGS"
    k = parser.parse_range(tokens[2], 1, 100000)
    if k is None:
        return "ERR ARGS"
    ordered = top_videos(st, kind, k)
    return "\n".join(rank_lines(ordered, k))
