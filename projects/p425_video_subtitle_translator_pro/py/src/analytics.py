"""Aggregate statistics and deterministic SRT/VTT/TXT export."""

import parser
import store
import ranking

FORMATS = ("srt", "vtt", "txt")


def err(code):
    return ["ERR " + code]


def fmt_time(ms, comma):
    hours = ms // 3600000
    minutes = (ms % 3600000) // 60000
    seconds = (ms % 60000) // 1000
    millis = ms % 1000
    sep = "," if comma else "."
    return "%02d:%02d:%02d%s%03d" % (hours, minutes, seconds, sep, millis)


def valid_format(fmt):
    for name in FORMATS:
        if name == fmt:
            return True
    return False


def run_stats(state, args):
    if len(args) != 1:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    cues = video.sorted_cues()
    n = len(cues)
    translated = 0
    chars = 0
    dur_sum = 0
    risk_sum = 0
    durs = []
    for cue in cues:
        if cue.status != "raw":
            translated += 1
        chars += ranking.cue_chars(cue)
        dur = cue.duration()
        dur_sum += dur
        durs.append(dur)
        risk_sum += ranking.cue_risk(cue)
    coverage = 0
    mean = 0
    median = 0
    if n > 0:
        coverage = translated * 10000 // n
        mean = dur_sum // n
        durs.sort()
        median = durs[(n - 1) // 2]
    line = "STATS %s cues=%d translated=%d coverage_bp=%d chars=%d mean_ms=%d median_ms=%d min_start=%d max_end=%d risk=%d"
    return [line % (video.vid, n, translated, coverage, chars, mean, median,
                    video.span_start(), video.span_end(), risk_sum)]


def run_export(state, args):
    if len(args) != 2:
        return err("ARGC")
    if not parser.valid_id(args[0]):
        return err("BAD_ID")
    video = store.lookup(state["store"], args[0])
    if video is None:
        return err("NO_VIDEO")
    fmt = args[1]
    if not valid_format(fmt):
        return err("FORMAT")
    cues = video.sorted_cues()
    lines = ["EXPORT %s %s %d" % (video.vid, fmt, len(cues))]
    if fmt == "vtt":
        lines.append("WEBVTT")
        lines.append("")
    pos = 1
    for cue in cues:
        text = cue.current_text()
        if fmt == "srt":
            lines.append("%d" % pos)
            lines.append("%s --> %s" % (fmt_time(cue.start, True), fmt_time(cue.end, True)))
            lines.append(text)
            lines.append("")
        elif fmt == "vtt":
            lines.append("%s --> %s" % (fmt_time(cue.start, False), fmt_time(cue.end, False)))
            lines.append(text)
            lines.append("")
        else:
            lines.append("%d [%s --> %s] %s" % (pos, fmt_time(cue.start, False), fmt_time(cue.end, False), text))
        pos += 1
    return lines
