"""Integer-only project statistics and report line construction."""

from parser import fail, valid_id
from ranking import best_cue


def count_words(text):
    return len(text.split())


def stats(store, tokens):
    if len(tokens) != 2:
        return [fail("SYNTAX")]
    pid = tokens[1]
    if not valid_id(pid):
        return [fail("ARG")]
    project = store.get(pid)
    if project is None:
        return [fail("NO_PROJECT")]
    count = len(project.cues)
    if count == 0:
        return ["STATS 0 0 0 0 0 0 0 0"]
    durations = sorted(cue.end - cue.start for cue in project.cues)
    translated = sum(1 for cue in project.cues if cue.translation(project.dst) is not None)
    coverage = translated * 10000 // count
    mean = sum(durations) // count
    median = durations[(count - 1) // 2]
    words = sum(count_words(cue.text) for cue in project.cues)
    best, score = best_cue(project, project.dst)
    best_idx = best.idx if best is not None else 0
    return ["STATS %d %d %d %d %d %d %d %d" % (count, translated, coverage, mean, median, words, best_idx, score)]
