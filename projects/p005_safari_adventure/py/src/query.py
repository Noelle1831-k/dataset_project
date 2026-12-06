from parser import in_range, parse_int, valid_terrain
from store import animal_count, sorted_animals, total_score, tracked_count
from ranking import rank_animals
from analytics import cmd_stats


def format_animal(animal):
    tracked = 1 if animal["tracked"] else 0
    return (
        f"ANIMAL id={animal['id']} species={animal['species']} habitat={animal['habitat']} "
        f"rarity={animal['rarity']} points={animal['points']} tracked={tracked} "
        f"dist={animal['distance']} photos={animal['photos']} score={animal['score']}"
    )


def query_state(engine):
    return (
        f"STATE terrain={engine['terrain']} day={engine['day']} water={engine['water']} "
        f"supplies={engine['supplies']} animals={animal_count(engine)} "
        f"tracked={tracked_count(engine)} score={total_score(engine)}"
    )


def query_list(engine, habitat, mode):
    if not (valid_terrain(habitat) or habitat == "any"):
        return "ERR QUERY"
    if mode not in ("any", "tracked", "untracked"):
        return "ERR QUERY"
    rows = []
    for animal in sorted_animals(engine):
        if habitat != "any" and animal["habitat"] != habitat:
            continue
        if mode == "tracked" and not animal["tracked"]:
            continue
        if mode == "untracked" and animal["tracked"]:
            continue
        rows.append(animal)
    subtotal = 0
    for animal in rows:
        subtotal += animal["score"]
    lines = [f"LIST count={len(rows)} total_score={subtotal}"]
    for animal in rows:
        lines.append(format_animal(animal))
    return "\n".join(lines)


def query_rank(engine, limit):
    rows = rank_animals(engine, limit)
    lines = [f"RANK count={len(rows)}"]
    for animal in rows:
        lines.append(format_animal(animal))
    return "\n".join(lines)


def cmd_query(engine, tokens):
    if not engine["initialized"]:
        return "ERR STATE"
    if len(tokens) == 2 and tokens[1] == "STATE":
        return query_state(engine)
    if len(tokens) == 2 and tokens[1] == "STATS":
        return cmd_stats(engine)
    if len(tokens) == 4 and tokens[1] == "LIST":
        return query_list(engine, tokens[2], tokens[3])
    if len(tokens) == 3 and tokens[1] == "RANK":
        limit = parse_int(tokens[2])
        if limit is None:
            return "ERR SYNTAX"
        if not in_range(limit, 1, 64):
            return "ERR RANGE"
        return query_rank(engine, limit)
    return "ERR QUERY"
