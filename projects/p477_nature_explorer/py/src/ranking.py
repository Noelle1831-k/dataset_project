"""Deterministic multi-key conservation ranking."""

from parser import is_habitat, parse_int


def score_of(entity):
    return entity.rarity * 100 + entity.count


def rank_key(entity):
    return (-score_of(entity), entity.name, entity.id)


def cmd_rank(store, args):
    if len(args) != 2:
        print("ERR ARG")
        return
    limit = parse_int(args[0])
    if limit is None:
        print("ERR ARG")
        return
    if limit < 1 or limit > 10000:
        print("ERR DOMAIN")
        return
    habitat = args[1]
    if habitat != "ALL" and not is_habitat(habitat):
        print("ERR DOMAIN")
        return
    pool = []
    for entity in store.items:
        if habitat == "ALL" or entity.habitat == habitat:
            pool.append(entity)
    pool.sort(key=rank_key)
    emitted = min(limit, len(pool))
    for pos in range(emitted):
        entity = pool[pos]
        print("{}|{}|{}|{}|{}|{}|{}|{}".format(pos + 1, entity.id,
              entity.kind, entity.habitat, entity.rarity, entity.count,
              entity.name, score_of(entity)))
    print("END " + str(emitted))
