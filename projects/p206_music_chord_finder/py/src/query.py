"""Filtered chord listing over stable, ranked timeline rows."""

import ranking
from parser import in_range, is_identifier, parse_int, quality_index
from store import find_song


def cmd_query(store, args):
    if len(args) != 4:
        return "ERR ARGS"
    song_id, quality, lo_token, hi_token = args
    if not is_identifier(song_id):
        return "ERR ID"
    low = parse_int(lo_token)
    high = parse_int(hi_token)
    if low is None or high is None:
        return "ERR TYPE"
    if not in_range(low, 1, 2147483647) or not in_range(high, low, 2147483647):
        return "ERR RANGE"
    wanted = quality.lower()
    if wanted != "any" and quality_index(wanted) < 0:
        return "ERR QUALITY"
    song = find_song(store, song_id)
    if song is None:
        return "ERR NO_SONG"
    lines = []
    rows = ranking.ordered_chords(song)
    index = 0
    count = 0
    while index < len(rows):
        position, start, chord = rows[index]
        index += 1
        if position < low or position > high:
            continue
        if wanted != "any" and chord["quality"] != wanted:
            continue
        lines.append("Q {} {} {} {} {}".format(
            position, start, chord["root"], chord["quality"], chord["beats"]
        ))
        count += 1
    lines.append("QEND " + str(count))
    return "\n".join(lines)
