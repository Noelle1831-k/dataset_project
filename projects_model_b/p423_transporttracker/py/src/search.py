"""Predicate filtering, range scanning, multi-key sorting and top-K ranking."""

import domain
import lexer

FILTER_KEYS = ("mode", "status", "route", "min_score", "max_score")
FILTER_MIN_PAIRS = 1
FILTER_MAX_PAIRS = 3
RANK_MIN = 1
RANK_MAX = 200


def parse_filter(tokens):
    """Decode one to three key=value terms into a typed criteria map."""
    pairs = lexer.decode_pairs(tokens, FILTER_KEYS, FILTER_MIN_PAIRS, FILTER_MAX_PAIRS)
    criteria = {}
    for key, val in pairs.items():
        if key == "mode":
            if val not in domain.MODES:
                raise lexer.LexError(lexer.ERR_BADARG, val)
            criteria[key] = val
        elif key == "status":
            if val not in domain.STATUSES:
                raise lexer.LexError(lexer.ERR_BADARG, val)
            criteria[key] = val
        elif key == "route":
            criteria[key] = lexer.decode_word(val, 1, 16)
        else:
            criteria[key] = lexer.decode_int(val, 0, domain.SCORE_BASE)
    return criteria


def matches(vehicle, criteria):
    """Evaluate every active predicate in the criteria map."""
    if "mode" in criteria and vehicle.mode != criteria["mode"]:
        return False
    if "route" in criteria and vehicle.route != criteria["route"]:
        return False
    score = domain.score_of(vehicle)
    if "min_score" in criteria and score < criteria["min_score"]:
        return False
    if "max_score" in criteria and score > criteria["max_score"]:
        return False
    if "status" in criteria and domain.status_of(vehicle) != criteria["status"]:
        return False
    return True


def rank_key(vehicle):
    """Sort key: score desc, delay asc, id asc for total determinism."""
    return (-domain.score_of(vehicle), vehicle.delay_sec, vehicle.vid)


def render_filter(repo, tokens):
    criteria = parse_filter(tokens)
    hits = []
    for vehicle in repo.records():
        if matches(vehicle, criteria):
            hits.append(vehicle)
    lines = ["MATCH " + str(len(hits))]
    for vehicle in hits:
        score = domain.score_of(vehicle)
        lines.append("{0} {1} {2} {3} {4}".format(
            vehicle.vid, vehicle.mode, vehicle.route,
            domain.status_of(vehicle), score))
    return lines


def render_leaderboard(repo, tokens):
    if len(tokens) != 1:
        raise lexer.LexError(lexer.ERR_SYNTAX, "LEADERBOARD")
    limit = lexer.decode_int(tokens[0], RANK_MIN, RANK_MAX)
    if len(repo) == 0:
        raise lexer.LexError(lexer.ERR_EMPTY, "registry")
    ordered = sorted(repo.records(), key=rank_key)
    lines = []
    shown = 0
    for vehicle in ordered:
        if shown >= limit:
            break
        shown += 1
        lines.append("RANK {0} {1} {2} {3}".format(
            shown, vehicle.vid, vehicle.mode, domain.score_of(vehicle)))
    return lines
