"""Predicate filtering, multi-key sorting, and top-K ranking."""
from domain import SPORTS, prevention_score, status_for
from lexer import as_int, unknown_args
from metrics import format_episode, format_rank, summarize


def filter_episodes(repository, args):
    """Filter episodes and render them in deterministic priority order."""
    bad = unknown_args(args, {"sport", "status", "min_severity"})
    if bad is not None:
        return False, ["ERR BAD_ARG"]
    sport = None
    if "sport" in args:
        sport = args["sport"].lower()
        if sport not in SPORTS:
            return False, ["ERR BAD_SPORT"]
    status = None
    if "status" in args:
        status = args["status"].lower()
        if status not in {"open", "rehab", "cleared"}:
            return False, ["ERR BAD_STATUS"]
    minimum, err = as_int(args, "min_severity", 1, 5, required=False)
    if err is not None:
        return False, ["ERR " + err]
    if minimum is None:
        minimum = 1
    selected = []
    for episode in repository.episodes.values():
        if sport is not None and repository.athlete(episode.athlete_id).sport != sport:
            continue
        if status is not None and status_for(episode.progress) != status:
            continue
        if episode.severity < minimum:
            continue
        selected.append(episode)
    selected.sort(key=lambda item: (-item.severity, -item.days, item.episode_id))
    lines = ["OK FILTER count=" + str(len(selected))]
    for episode in selected:
        lines.append(format_episode(episode))
    return True, lines


def leaderboard(repository, args):
    """Rank athletes by integer prevention score with stable tie-breaks."""
    bad = unknown_args(args, {"top", "sport"})
    if bad is not None:
        return False, ["ERR BAD_ARG"]
    top, err = as_int(args, "top", 1, 20)
    if err is not None:
        return False, ["ERR " + err]
    sport = None
    if "sport" in args:
        sport = args["sport"].lower()
        if sport not in SPORTS:
            return False, ["ERR BAD_SPORT"]
    ranked = []
    for athlete in repository.athletes.values():
        if sport is not None and athlete.sport != sport:
            continue
        episodes = repository.episodes_for(athlete.athlete_id)
        ranked.append((athlete, prevention_score(athlete, episodes), summarize(episodes)))
    ranked.sort(key=lambda row: (-row[1], row[0].athlete_id))
    chosen = ranked[:top]
    lines = ["OK LEADERBOARD count=" + str(len(chosen))]
    rank = 1
    for athlete, score, stats in chosen:
        lines.append(format_rank(rank, athlete.athlete_id, score, stats))
        rank += 1
    return True, lines
