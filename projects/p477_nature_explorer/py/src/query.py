"""Filtered, ID-ordered listing over the live journal."""

from parser import is_habitat, is_kind, parse_int


def cmd_list(store, args):
    if len(args) < 2 or len(args) > 3:
        print("ERR ARG")
        return
    kind_filter = args[0]
    habitat_filter = args[1]
    if kind_filter != "ALL" and not is_kind(kind_filter):
        print("ERR DOMAIN")
        return
    if habitat_filter != "ALL" and not is_habitat(habitat_filter):
        print("ERR DOMAIN")
        return
    threshold = 0
    if len(args) == 3:
        threshold = parse_int(args[2])
        if threshold is None:
            print("ERR ARG")
            return
        if threshold < 0 or threshold > 100:
            print("ERR DOMAIN")
            return
    emitted = 0
    for entity in store.items:
        if kind_filter != "ALL" and entity.kind != kind_filter:
            continue
        if habitat_filter != "ALL" and entity.habitat != habitat_filter:
            continue
        if entity.rarity < threshold:
            continue
        print("{}|{}|{}|{}|{}|{}".format(entity.id, entity.kind,
              entity.habitat, entity.rarity, entity.count, entity.name))
        emitted += 1
    print("END " + str(emitted))
