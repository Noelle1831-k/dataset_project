"""Stateful command operations and injury-prevention policy."""
from domain import advice_for, prevention_score, status_for
from lexer import as_int, as_sport, as_token, unknown_args
from metrics import summarize


class OperationEngine:
    """Applies validated mutations and computes athlete plans."""

    def __init__(self, repository):
        self.repository = repository

    def register(self, args, sport):
        """Create one athlete after enforcing uniqueness."""
        bad = unknown_args(args, {"id", "sport", "readiness", "name"})
        if bad is not None:
            return False, ["ERR BAD_ARG"]
        athlete_id, err = as_token(args, "id")
        if err is not None:
            return False, ["ERR " + err]
        readiness, err = as_int(args, "readiness", 0, 100)
        if err is not None:
            return False, ["ERR " + err]
        if self.repository.athlete(athlete_id) is not None:
            return False, ["ERR DUP_ID"]
        name = ""
        if "name" in args:
            name, err = as_token(args, "name")
            if err is not None:
                return False, ["ERR " + err]
        self.repository.add_athlete_from(athlete_id, sport, readiness, name)
        return True, ["OK REGISTER athlete=" + athlete_id + " sport=" + sport +
                      " readiness=" + str(readiness)]

    def log(self, args):
        """Record a new open injury episode."""
        bad = unknown_args(args, {"athlete", "injury", "severity", "days"})
        if bad is not None:
            return False, ["ERR BAD_ARG"]
        athlete_id, err = as_token(args, "athlete")
        if err is not None:
            return False, ["ERR " + err]
        injury, err = as_token(args, "injury")
        if err is not None:
            return False, ["ERR " + err]
        severity, err = as_int(args, "severity", 1, 5)
        if err is not None:
            return False, ["ERR " + err]
        days, err = as_int(args, "days", 1, 365)
        if err is not None:
            return False, ["ERR " + err]
        if self.repository.athlete(athlete_id) is None:
            return False, ["ERR NOT_FOUND"]
        episode = self.repository.add_episode(athlete_id, injury, severity, days)
        return True, ["OK LOG episode=" + episode.episode_id + " athlete=" + athlete_id +
                      " status=" + status_for(episode.progress)]

    def update(self, args):
        """Advance progress and derive the public status."""
        bad = unknown_args(args, {"episode", "progress"})
        if bad is not None:
            return False, ["ERR BAD_ARG"]
        episode_id, err = as_token(args, "episode")
        if err is not None:
            return False, ["ERR " + err]
        progress, err = as_int(args, "progress", 0, 100)
        if err is not None:
            return False, ["ERR " + err]
        episode = self.repository.episode(episode_id)
        if episode is None:
            return False, ["ERR NOT_FOUND"]
        episode.progress = progress
        return True, ["OK UPDATE episode=" + episode_id + " progress=" + str(progress) +
                      " status=" + status_for(progress)]

    def plan(self, args):
        """Render a compact prevention summary for one athlete."""
        bad = unknown_args(args, {"athlete"})
        if bad is not None:
            return False, ["ERR BAD_ARG"]
        athlete_id, err = as_token(args, "athlete")
        if err is not None:
            return False, ["ERR " + err]
        athlete = self.repository.athlete(athlete_id)
        if athlete is None:
            return False, ["ERR NOT_FOUND"]
        episodes = self.repository.episodes_for(athlete_id)
        score = prevention_score(athlete, episodes)
        stats = summarize(episodes)
        active = stats["open"] + stats["rehab"]
        line = ("OK PLAN athlete=" + athlete_id + " score=" + str(score) +
                " open=" + str(stats["open"]) + " rehab=" + str(stats["rehab"]) +
                " cleared=" + str(stats["cleared"]) + " avg_severity=" +
                str(stats["avg_severity"]) + " median_days=" + str(stats["median_days"]) +
                " advice=" + advice_for(score, active))
        return True, [line]
