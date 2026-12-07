#!/usr/bin/env python3
"""Fantasy Town Builder stdin-to-stdout command dispatcher."""
import sys
import analytics
import history
import mutations
import query
import ranking
import store
from parser import command_key, parse_int, tokenize

ERROR_NAMES = {
    mutations.ERR_ARG: "ARG",
    mutations.ERR_TYPE: "TYPE",
    mutations.ERR_SLOT: "SLOT",
    mutations.ERR_DUP: "DUP",
    mutations.ERR_RESOURCE: "RESOURCE",
    mutations.ERR_NOTFOUND: "NOTFOUND",
    mutations.ERR_MAXLEVEL: "MAXLEVEL",
    mutations.ERR_LIMIT: "LIMIT",
}


def fail(code):
    print("ERR " + code)


def mapped_error(code):
    fail(ERROR_NAMES.get(code, "ARG"))


def print_query(town, args):
    if len(args) != 2:
        fail("ARG")
        return
    type_filter = args[0]
    if type_filter != "ALL" and store.type_index(type_filter) < 0:
        fail("TYPE")
        return
    min_level = parse_int(args[1], 0, store.MAX_LEVEL)
    if min_level is None:
        fail("ARG")
        return
    rows = query.query_rows(town, type_filter, min_level)
    print("OK QUERY " + str(len(rows)))
    for row in rows:
        print("B {} {} {} {} {}".format(row[0], row[1], row[2], row[3], row[4]))


def print_rank(town, args):
    if len(args) != 1:
        fail("ARG")
        return
    limit = parse_int(args[0], 1, store.MAX_SLOTS)
    if limit is None:
        fail("ARG")
        return
    rows = ranking.rank_rows(town, limit)
    print("OK RANK " + str(len(rows)))
    for index in range(len(rows)):
        print("{} {} {}".format(index + 1, rows[index][0], rows[index][1]))


def print_stats(town, args):
    if len(args) != 0:
        fail("ARG")
        return
    stats = analytics.town_stats(town)
    print("OK STATS")
    print("GOLD " + str(stats["gold"]))
    print("WOOD " + str(stats["wood"]))
    print("MANA " + str(stats["mana"]))
    print("TURN {} {}".format(stats["turn"], stats["max_turn"]))
    print("POP " + str(stats["population"]))
    print("HAPPY " + str(stats["happiness"]))
    print("PEAK " + str(stats["peak_pop"]))
    print("BUILDINGS " + str(stats["buildings"]))
    print("AVG_LEVEL " + str(stats["average_level"]))
    print("TOTAL_SCORE " + str(stats["total_score"]))
    print("TOP_SCORE " + str(stats["top_score"]))
    print("QUESTS " + str(stats["quests"]))


def print_state(town, args):
    if len(args) != 0:
        fail("ARG")
        return
    print("OK STATE")
    print("RES {} {} {}".format(town.gold, town.wood, town.mana))
    print("TURN {} {}".format(town.turn, town.max_turn))
    print("POP " + str(town.population))
    print("HAPPY " + str(town.happiness))
    print("BUILDINGS " + str(len(town.buildings)))
    for item in sorted(town.buildings, key=lambda value: value["id"]):
        print("B {} {} {} {}".format(item["id"], item["type"],
                                    item["slot"], item["level"]))


def dispatch(town, undo, cmd, args):
    if cmd == "QUIT":
        return town, False
    if cmd == "INIT":
        if len(args) != 4:
            fail("ARG")
            return town, True
        gold = parse_int(args[0], 0, 1000000000)
        wood = parse_int(args[1], 0, 1000000000)
        mana = parse_int(args[2], 0, 1000000000)
        max_turn = parse_int(args[3], 1, 100000)
        if None in (gold, wood, mana, max_turn):
            fail("ARG")
            return town, True
        town.reset(gold, wood, mana, max_turn)
        undo.clear()
        print("OK INIT")
        return town, True
    if not town.initialized:
        fail("NO_INIT")
        return town, True
    if cmd == "BUILD":
        if len(args) != 3:
            fail("ARG")
        else:
            building_id = parse_int(args[0], 1, 999999)
            slot = parse_int(args[2], 1, store.MAX_SLOTS)
            if building_id is None or slot is None:
                fail("ARG")
            else:
                snapshot = town.clone()
                result = mutations.build(town, building_id, args[1], slot)
                if result == mutations.OK:
                    undo.push(snapshot)
                    print("OK BUILD " + str(building_id))
                else:
                    mapped_error(result)
    elif cmd == "UPGRADE":
        if len(args) != 1:
            fail("ARG")
        else:
            building_id = parse_int(args[0], 1, 999999)
            if building_id is None:
                fail("ARG")
            else:
                snapshot = town.clone()
                result = mutations.upgrade(town, building_id)
                if result == mutations.OK:
                    undo.push(snapshot)
                    item = store.find_by_id(town, building_id)
                    print("OK UPGRADE {} {}".format(building_id, item["level"]))
                else:
                    mapped_error(result)
    elif cmd == "DEMOLISH":
        if len(args) != 1:
            fail("ARG")
        else:
            building_id = parse_int(args[0], 1, 999999)
            if building_id is None:
                fail("ARG")
            else:
                snapshot = town.clone()
                result, refund = mutations.demolish(town, building_id)
                if result == mutations.OK:
                    undo.push(snapshot)
                    print("OK DEMOLISH {} {}".format(building_id, refund))
                else:
                    mapped_error(result)
    elif cmd == "TICK":
        if len(args) != 1:
            fail("ARG")
        else:
            turns = parse_int(args[0], 1, 1000)
            if turns is None:
                fail("ARG")
            else:
                snapshot = town.clone()
                result, result_town = mutations.tick(town, turns)
                if result == mutations.OK:
                    undo.push(snapshot)
                    print("OK TICK {} G {} W {} M {} P {} H {}".format(
                        turns, result_town.gold, result_town.wood,
                        result_town.mana, result_town.population,
                        result_town.happiness))
                else:
                    mapped_error(result)
    elif cmd == "QUERY":
        print_query(town, args)
    elif cmd == "RANK":
        print_rank(town, args)
    elif cmd == "STATS":
        print_stats(town, args)
    elif cmd == "STATE":
        print_state(town, args)
    elif cmd == "UNDO":
        if len(args) != 0:
            fail("ARG")
        else:
            snapshot = undo.undo()
            if snapshot is None:
                fail("EMPTY")
            else:
                town = snapshot
                print("OK UNDO")
    else:
        fail("CMD")
    return town, True


def run():
    town = store.Town()
    undo = history.History()
    for line in sys.stdin:
        tokens = tokenize(line)
        if len(tokens) == 0:
            continue
        cmd = command_key(tokens)
        if cmd == "QUIT":
            break
        town, keep_going = dispatch(town, undo, cmd, tokens[1:])
        if not keep_going:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
