import parser


def sort_key(clip):
    duration = clip["end"] - clip["start"]
    return (-duration, clip["start"], clip["id"])


def ranked_lines(store, count_text):
    count = parser.parse_int(count_text)
    if count is None:
        return ["ERR ARG"]
    if count <= 0 or count > 1000:
        return ["ERR RANGE"]
    ordered = sorted(store.all_clips(), key=sort_key)
    lines = []
    position = 1
    for clip in ordered:
        if position > count:
            break
        duration = clip["end"] - clip["start"]
        lines.append("RANK {} {} {}".format(position, clip["id"], duration))
        position += 1
    if len(lines) == 0:
        return ["NONE"]
    return lines
