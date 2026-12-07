"""Predicate filtering, multi-key ordering and top-K leaderboards."""

import domain
import lexer

SORT_KEYS = ("SCORE", "GOLD", "HP", "NAME", "ID")


def _sort_token(pairs):
    """Decode the optional sort key, defaulting to score."""
    if "sort" not in pairs:
        return "SCORE", None
    token, err = lexer.as_upper(pairs["sort"])
    if err is not None or token not in SORT_KEYS:
        return "", "ARG"
    return token, None


def _filter_args(pairs):
    """Decode class / min_gold / limit into a typed tuple or an error."""
    klass = None
    if "class" in pairs:
        klass, err = lexer.as_upper(pairs["class"])
        if err is not None or not domain.is_class(klass):
            return None, "ARG"
    min_gold = 0
    if "min_gold" in pairs:
        min_gold, err = lexer.as_int(pairs["min_gold"])
        if err is not None or not lexer.in_range(min_gold, 0, 1000000):
            return None, "ARG"
    limit = domain.MAX_HEROES
    if "limit" in pairs:
        limit, err = lexer.as_int(pairs["limit"])
        if err is not None or not lexer.in_range(limit, 1, domain.MAX_HEROES):
            return None, "ARG"
    return (klass, min_gold, limit), None


def _order_key(sort_token, hero):
    """Composite ordering: primary per token, gold desc, id asc."""
    if sort_token == "NAME":
        return (hero.name, -hero.gold, hero.hid)
    if sort_token == "GOLD":
        return (-hero.gold, -hero.score, hero.hid)
    if sort_token == "HP":
        return (-hero.hp, -hero.gold, hero.hid)
    if sort_token == "ID":
        return (hero.hid, -hero.gold, hero.hid)
    return (-hero.score, -hero.gold, hero.hid)


def render_filter(repo, pairs):
    """REPORT mode=filter: predicate scan plus deterministic ordering."""
    args, err = _filter_args(pairs)
    sort_token, err2 = _sort_token(pairs)
    if err is not None or err2 is not None:
        return ["ERR ARG"]
    klass, min_gold, limit = args

    candidates = []
    for hero in repo.all():
        if klass is not None and hero.klass != klass:
            continue
        if hero.gold < min_gold:
            continue
        candidates.append(hero)
    candidates.sort(key=lambda h: _order_key(sort_token, h))
    shown = candidates[:limit]
    lines = ["OK REPORT mode=filter matched=%d shown=%d"
             % (len(candidates), len(shown))]
    for hero in shown:
        lines.append(domain.match_line(hero))
    return lines


def top_k(repo, k):
    """K highest-scoring heroes with full multi-key tie-breaking."""
    heroes = repo.all()
    heroes.sort(key=lambda h: (-h.score, -h.gold, h.hid))
    return heroes[:k]


def render_board(repo, pairs):
    """REPORT mode=board: ranked leaderboard."""
    k = 3
    if "k" in pairs:
        k, err = lexer.as_int(pairs["k"])
        if err is not None or not lexer.in_range(k, 1, domain.MAX_HEROES):
            return ["ERR ARG"]
    rows = top_k(repo, k)
    lines = ["OK REPORT mode=board k=%d total=%d" % (k, repo.count())]
    rank = 0
    for hero in rows:
        rank += 1
        lines.append("RANK %d id=%d name=%s score=%d" % (rank, hero.hid, hero.name, hero.score))
    return lines
