from parser import parse_int, arity
from store import find_facility, find_guest
from store import total_capacity, total_appeal, active_guests, occupied_party
import analytics


def report_facility(state, fid):
    idx = find_facility(state, fid)
    if idx < 0:
        print("ERR NOTFOUND")
        return
    f = state.facilities[idx]
    print(f"FAC {f.fid} {f.kind} {f.size} {f.appeal} {f.capacity} {f.income} {f.upkeep}")


def report_guest(state, gid):
    idx = find_guest(state, gid)
    if idx < 0:
        print("ERR NOTFOUND")
        return
    g = state.guests[idx]
    avg = analytics.average(g.happy_sum, g.stayed)
    print(f"GUEST {g.gid} {g.party} {g.pref} {g.nights} {g.stayed} {1 if g.active else 0} {g.spent} {avg}")


def report_stats(state):
    cap = total_capacity(state)
    appeal = total_appeal(state)
    act = len(active_guests(state))
    occupied = occupied_party(state)
    net = state.revenue_total - state.upkeep_total
    avg = analytics.average(state.happy_total, state.stayed_total)
    print(f"STATS {state.day} {state.capital} {len(state.facilities)} {cap} {appeal} {act} {occupied} {state.revenue_total} {state.upkeep_total} {net} {avg}")


def cmd_report(state, tokens):
    if len(tokens) < 2:
        print("ERR SYNTAX")
        return
    if tokens[1] == "STATS":
        if len(tokens) != 2:
            print("ERR SYNTAX")
        else:
            report_stats(state)
        return
    if len(tokens) != 3:
        print("ERR SYNTAX")
        return
    if tokens[1] == "FAC":
        fid = parse_int(tokens[2], 1, 9999)
        if fid is None:
            print("ERR ARG")
        else:
            report_facility(state, fid)
    elif tokens[1] == "GUEST":
        gid = parse_int(tokens[2], 1, 9999)
        if gid is None:
            print("ERR ARG")
        else:
            report_guest(state, gid)
    else:
        print("ERR SYNTAX")
