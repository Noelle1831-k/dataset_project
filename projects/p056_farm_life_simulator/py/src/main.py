import sys

from analytics import stats_text
from history import History
from mutations import buy, harvest, plant, sell, step
from parser import ANIMALS, CROPS, GOODS, SEASONS, index_in, parse_int, tokenize, upper
from query import query_animals, query_crops, query_inventory, query_market
from ranking import rank_lines
from store import Farm


def print_state(farm):
    print("STATE day=%d season=%s weather=%s cash=%d energy=%d xp=%d level=%d" % (
        farm.day, SEASONS[farm.season],
        ("SUNNY", "CLOUDY", "RAIN", "STORM")[farm.day % 4],
        farm.cash, farm.energy, farm.xp, farm.level()))
    print("FARM crops=%d animals=%d" % (len(farm.crops), sum(a["qty"] for a in farm.animals)))
    print("GOODS WHEAT=%d CARROT=%d CORN=%d EGG=%d MILK=%d WOOL=%d" % tuple(farm.stock))
    print("HISTORY depth=%d" % farm.history.depth())


def process(farm, history, tokens):
    cmd = upper(tokens[0])
    if cmd == "QUIT":
        return False
    if cmd == "INIT":
        if len(tokens) != 4:
            print("ERR ARGS")
            return True
        cash = parse_int(tokens[1])
        energy = parse_int(tokens[2])
        season = index_in(SEASONS, tokens[3])
        if cash is None or energy is None or cash < 0 or energy < 0 or season < 0:
            print("ERR ARGS")
            return True
        new_farm = Farm(cash, energy, season)
        farm.__dict__.update(new_farm.__dict__)
        history.clear()
        print("OK INIT day=0 cash=%d energy=%d season=%s" % (cash, energy, SEASONS[season]))
        return True
    if farm.day < 0:
        print("ERR NO_INIT")
        return True
    if cmd == "PLANT":
        if len(tokens) != 3:
            print("ERR ARGS")
        else:
            kind = index_in(CROPS, tokens[1])
            qty = parse_int(tokens[2])
            if kind < 0 or qty is None:
                print("ERR ARGS")
            else:
                before = farm.snapshot()
                ok, message = plant(farm, kind, qty)
                if ok:
                    history.push_state(before)
                print(message)
    elif cmd == "STEP":
        if len(tokens) != 2:
            print("ERR ARGS")
        else:
            days = parse_int(tokens[1])
            if days is None:
                print("ERR ARGS")
            else:
                before = farm.snapshot()
                ok, message = step(farm, days)
                if ok:
                    history.push_state(before)
                print(message)
    elif cmd == "HARVEST":
        if len(tokens) != 2:
            print("ERR ARGS")
        else:
            crop_id = parse_int(tokens[1])
            if crop_id is None:
                print("ERR ARGS")
            else:
                before = farm.snapshot()
                ok, message = harvest(farm, crop_id)
                if ok:
                    history.push_state(before)
                print(message)
    elif cmd == "BUY":
        if len(tokens) != 3:
            print("ERR ARGS")
        else:
            kind = index_in(ANIMALS, tokens[1])
            qty = parse_int(tokens[2])
            if kind < 0 or qty is None:
                print("ERR ARGS")
            else:
                before = farm.snapshot()
                ok, message = buy(farm, kind, qty)
                if ok:
                    history.push_state(before)
                print(message)
    elif cmd == "SELL":
        if len(tokens) != 3:
            print("ERR ARGS")
        else:
            good = index_in(GOODS, tokens[1])
            qty = parse_int(tokens[2])
            if good < 0 or qty is None:
                print("ERR ARGS")
            else:
                before = farm.snapshot()
                ok, message = sell(farm, good, qty)
                if ok:
                    history.push_state(before)
                print(message)
    elif cmd == "UNDO":
        if len(tokens) != 1:
            print("ERR ARGS")
        elif not history.undo(farm):
            print("ERR NO_HISTORY")
        else:
            print("OK UNDO day=%d cash=%d energy=%d" % (farm.day, farm.cash, farm.energy))
    elif cmd == "STATE":
        if len(tokens) != 1:
            print("ERR ARGS")
        else:
            print_state(farm)
    elif cmd == "QUERY":
        run_query(farm, tokens)
    elif cmd == "STATS":
        if len(tokens) != 1:
            print("ERR ARGS")
        else:
            for line in stats_text(farm):
                print(line)
            for line in rank_lines(farm):
                print(line)
    else:
        print("ERR UNKNOWN")
    return True


def run_query(farm, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        print("ERR ARGS")
        return
    category = upper(tokens[1])
    mode = upper(tokens[2]) if len(tokens) == 3 else ""
    if category == "CROPS":
        if mode not in ("", "READY", "GROWING"):
            print("ERR ARGS")
            return
        lines = query_crops(farm, mode)
    elif category == "ANIMALS":
        if mode not in ("", "YOUNG", "PRODUCING"):
            print("ERR ARGS")
            return
        lines = query_animals(farm, mode)
    elif category == "INVENTORY":
        if mode:
            print("ERR ARGS")
            return
        lines = query_inventory(farm)
    elif category == "MARKET":
        if mode:
            print("ERR ARGS")
            return
        lines = query_market(farm)
    else:
        print("ERR UNKNOWN")
        return
    for line in lines:
        print(line)


def main():
    farm = Farm(0, 0, 0)
    farm.day = -1
    history = History()
    farm.history = history
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        if not process(farm, history, tokens):
            return 0
    return 0


if __name__ == "__main__":
    sys.exit(main())
