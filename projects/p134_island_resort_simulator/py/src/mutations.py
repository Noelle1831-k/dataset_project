from parser import parse_int, parse_type, parse_pref, arity
from store import Facility, Guest, find_facility, find_guest, add_facility, add_guest
from store import total_capacity, total_appeal, total_upkeep, active_guests, occupied_party, type_exists
import history
import analytics


def cmd_build(state, tokens):
    if not arity(tokens, 4):
        print("ERR SYNTAX")
        return
    fid = parse_int(tokens[1], 1, 9999)
    kind = parse_type(tokens[2])
    size = parse_int(tokens[3], 1, 9)
    if fid is None or kind is None or size is None:
        print("ERR ARG")
        return
    if len(state.facilities) >= 64:
        print("ERR LIMIT")
        return
    if find_facility(state, fid) >= 0:
        print("ERR EXISTS")
        return
    cost, upkeep, capacity, appeal = analytics.metrics(kind, size)
    if state.capital < cost:
        print("ERR FUNDS")
        return
    history.push(state)
    state.capital -= cost
    add_facility(state, Facility(fid, kind, size, appeal, capacity, upkeep))
    print(f"OK BUILD {fid} {cost} {state.capital}")


def cmd_guest(state, tokens):
    if not arity(tokens, 5):
        print("ERR SYNTAX")
        return
    gid = parse_int(tokens[1], 1, 9999)
    nights = parse_int(tokens[2], 1, 30)
    party = parse_int(tokens[3], 1, 20)
    pref = parse_pref(tokens[4])
    if gid is None or nights is None or party is None or pref is None:
        print("ERR ARG")
        return
    if len(state.guests) >= 128:
        print("ERR LIMIT")
        return
    if find_guest(state, gid) >= 0:
        print("ERR EXISTS")
        return
    fee = party * 50
    if state.capital < fee:
        print("ERR FUNDS")
        return
    history.push(state)
    state.capital -= fee
    add_guest(state, Guest(gid, party, pref, nights))
    print(f"OK GUEST {gid} {fee} {state.capital}")


def cmd_step(state, tokens):
    if not arity(tokens, 2):
        print("ERR SYNTAX")
        return
    days = parse_int(tokens[1], 1, 30)
    if days is None:
        print("ERR ARG")
        return
    history.push(state)
    revenue = 0
    upkeep = 0
    for _ in range(days):
        state.day += 1
        day_revenue = 0
        cap = total_capacity(state)
        appeal = total_appeal(state)
        occupied = occupied_party(state)
        for guest in active_guests(state):
            sat = analytics.satisfaction(state, guest, cap, appeal, occupied)
            spend = guest.party * (50 + sat // 2)
            analytics.distribute(state, guest, spend)
            guest.spent += spend
            guest.happy_sum += sat
            guest.stayed += 1
            guest.nights -= 1
            if guest.nights <= 0:
                guest.active = False
            state.revenue_total += spend
            state.happy_total += sat
            state.stayed_total += 1
            day_revenue += spend
        pay = total_upkeep(state)
        state.upkeep_total += pay
        state.capital += day_revenue - pay
        revenue += day_revenue
        upkeep += pay
    active = len(active_guests(state))
    print(f"OK STEP {days} {revenue} {upkeep} {revenue - upkeep} {state.capital} {active}")
