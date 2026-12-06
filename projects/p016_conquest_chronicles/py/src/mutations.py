"""State transitions for territories, training, battles and removal."""

import parser
import history
from store import MAX_ITEMS, Territory


def add(store, tokens):
    if len(tokens) != 6:
        print("ERR SYNTAX")
        return
    tid = parser.parse_int(tokens[1])
    if tid is None or tid < 1 or tid > 9999:
        print("ERR ARG")
        return
    if not parser.valid_name(tokens[2]):
        print("ERR NAME")
        return
    terrain = parser.terrain_id(tokens[3])
    if terrain < 0 or terrain > 4:
        print("ERR TERRAIN")
        return
    power = parser.parse_int(tokens[4])
    loyalty = parser.parse_int(tokens[5])
    if power is None or power < 1 or power > 99999:
        print("ERR ARG")
        return
    if loyalty is None or loyalty < 0 or loyalty > 100:
        print("ERR ARG")
        return
    if store.find(tid) is not None:
        print("ERR EXISTS")
        return
    if store.count() >= MAX_ITEMS:
        print("ERR CAPACITY")
        return
    history.record(store)
    store.add(Territory(tid, tokens[2], terrain, power, loyalty))
    print("OK ADD", tid, store.territory_score(store.find(tid)))


def train(store, tokens):
    if len(tokens) != 4:
        print("ERR SYNTAX")
        return
    tid = parser.parse_int(tokens[1])
    gold = parser.parse_nonneg(tokens[2])
    food = parser.parse_nonneg(tokens[3])
    if tid is None or tid < 1 or tid > 9999:
        print("ERR ARG")
        return
    if gold is None or gold > 1000000000 or food is None or food > 1000000000:
        print("ERR ARG")
        return
    if gold == 0 and food == 0:
        print("ERR ARG")
        return
    item = store.find(tid)
    if item is None:
        print("ERR NOTFOUND")
        return
    if gold > store.gold or food > store.food:
        print("ERR RESOURCE")
        return
    history.record(store)
    store.gold -= gold
    store.food -= food
    gain = gold // 2 + food // 3
    item.power = min(99999, item.power + gain)
    item.loyalty = min(100, item.loyalty + (gold + food) // 25)
    print("OK TRAIN", tid, item.power, item.loyalty)


def attack(store, tokens):
    if len(tokens) != 3:
        print("ERR SYNTAX")
        return
    first = parser.parse_int(tokens[1])
    second = parser.parse_int(tokens[2])
    if first is None or second is None or first < 1 or second < 1 or first > 9999 or second > 9999:
        print("ERR ARG")
        return
    attacker = store.find(first)
    defender = store.find(second)
    if attacker is None or defender is None:
        print("ERR NOTFOUND")
        return
    if attacker.tid == defender.tid:
        print("ERR STATE")
        return
    atk = attacker.power * 100 + attacker.loyalty * 2 + parser.ATTACK_BONUS[attacker.terrain] + store.gold // 10
    defense = defender.power * 100 + defender.loyalty * 2 + parser.DEFENSE_BONUS[defender.terrain] + store.food // 10
    if atk == defense:
        print("OK ATTACK", 0, atk, defense, defender.power, store.gold, store.food)
        return
    history.record(store)
    if atk > defense:
        defender.power = max(1, defender.power // 2)
        defender.loyalty = max(0, defender.loyalty - 10)
        attacker.loyalty = min(100, attacker.loyalty + 10)
        loot = defender.power // 10
        store.gold += loot
        winner = attacker.tid
        loser_power = defender.power
    else:
        attacker.power = max(1, attacker.power // 3)
        attacker.loyalty = max(0, attacker.loyalty - 8)
        defender.loyalty = min(100, defender.loyalty + 6)
        spoils = attacker.power // 10
        store.food += spoils
        winner = defender.tid
        loser_power = attacker.power
    print("OK ATTACK", winner, atk, defense, loser_power, store.gold, store.food)


def raze(store, tokens):
    if len(tokens) != 2:
        print("ERR SYNTAX")
        return
    tid = parser.parse_int(tokens[1])
    if tid is None or tid < 1 or tid > 9999:
        print("ERR ARG")
        return
    item = store.find(tid)
    if item is None:
        print("ERR NOTFOUND")
        return
    history.record(store)
    store.remove(tid)
    print("OK RAZE", tid, store.count())
