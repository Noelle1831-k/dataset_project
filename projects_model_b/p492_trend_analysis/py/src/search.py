"""Predicate filtering, deterministic ordering and leaderboards."""

from domain import CATEGORIES, valid_word
from lexer import parse_enum, parse_int, parse_pairs

FILTER_KEYS = {"id", "category", "min_reach", "max_reach", "min_score",
               "max_score", "sentiment", "sort", "order", "limit"}
SORTS = {"score", "reach", "sentiment", "id"}


def _decode_filter(tokens):
    pairs, err = parse_pairs(tokens, FILTER_KEYS)
    if err:
        return None, err
    query = {"sort": "score", "order": "desc", "limit": 500}
    if "id" in pairs:
        if not valid_word(pairs["id"], 16, "_"):
            return None, "ARG"
        query["id"] = pairs["id"]
    if "category" in pairs:
        value, err = parse_enum(pairs["category"], CATEGORIES)
        if err:
            return None, err
        query["category"] = value
    for key in ("min_reach", "max_reach"):
        if key in pairs:
            value, err = parse_int(pairs[key], 0, 1000000)
            if err:
                return None, err
            query[key] = value
    for key in ("min_score", "max_score"):
        if key in pairs:
            value, err = parse_int(pairs[key], 0, 2000000)
            if err:
                return None, err
            query[key] = value
    if "sentiment" in pairs:
        value, err = parse_int(pairs["sentiment"], -100, 100)
        if err:
            return None, err
        query["sentiment"] = value
    if "sort" in pairs:
        value, err = parse_enum(pairs["sort"], SORTS)
        if err:
            return None, err
        query["sort"] = value
    if "order" in pairs:
        value, err = parse_enum(pairs["order"], {"asc", "desc"})
        if err:
            return None, err
        query["order"] = value
    if "limit" in pairs:
        value, err = parse_int(pairs["limit"], 1, 500)
        if err:
            return None, err
        query["limit"] = value
    return query, None


def _primary(entity, field):
    if field == "score":
        return entity.score()
    if field == "reach":
        return entity.reach
    if field == "sentiment":
        return entity.sentiment
    return entity.id


def _matches(entity, query):
    if "id" in query and entity.id != query["id"]:
        return False
    if "category" in query and entity.category != query["category"]:
        return False
    if "min_reach" in query and entity.reach < query["min_reach"]:
        return False
    if "max_reach" in query and entity.reach > query["max_reach"]:
        return False
    score = entity.score()
    if "min_score" in query and score < query["min_score"]:
        return False
    if "max_score" in query and score > query["max_score"]:
        return False
    if "sentiment" in query and entity.sentiment != query["sentiment"]:
        return False
    return True


def select(items, query):
    """Filter then sort by primary value and id tie-break."""
    found = [entity for entity in items if _matches(entity, query)]
    found.sort(key=lambda entity: entity.id)
    field = query["sort"]
    found.sort(key=lambda entity: _primary(entity, field), reverse=query["order"] == "desc")
    return found[:query["limit"]]


def run_filter(items, tokens):
    """Execute FILTER and render canonical ITEM records."""
    query, err = _decode_filter(tokens)
    if err:
        return ["ERR " + err]
    found = select(items, query)
    lines = ["FILTER count=" + str(len(found))]
    for entity in found:
        lines.append("ITEM id=" + entity.id + " topic=" + entity.topic
                     + " category=" + entity.category
                     + " sentiment=" + str(entity.sentiment)
                     + " reach=" + str(entity.reach)
                     + " engagement=" + str(entity.engagement)
                     + " score=" + str(entity.score()))
    return lines


def leaderboard(items, tokens):
    """Execute LEADERBOARD: score descending, id ascending, top K."""
    pairs, err = parse_pairs(tokens, {"category", "k"})
    if err:
        return ["ERR " + err]
    category = None
    if "category" in pairs:
        category, err = parse_enum(pairs["category"], CATEGORIES)
        if err:
            return ["ERR " + err]
    k = 5
    if "k" in pairs:
        k, err = parse_int(pairs["k"], 1, 500)
        if err:
            return ["ERR " + err]
    pool = [entity for entity in items
            if category is None or entity.category == category]
    pool.sort(key=lambda entity: entity.id)
    pool.sort(key=lambda entity: entity.score(), reverse=True)
    pool = pool[:k]
    lines = ["LEADERBOARD count=" + str(len(pool))]
    for rank, entity in enumerate(pool, 1):
        lines.append("RANK " + str(rank) + " id=" + entity.id
                     + " score=" + str(entity.score()))
    return lines
