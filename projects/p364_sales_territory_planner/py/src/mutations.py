"""Successful territory mutations and inverse replay."""

from parser import (InputError, MAX_MONEY, parse_int, require_arity,
                    require_identifier)
from history import Entry
from store import MAX_TERRITORIES, Store, Territory


def _lookup(store, ident):
    territory = store.get(ident)
    if territory is None:
        raise InputError("NOT_FOUND")
    return territory


def add(store, history, args):
    require_arity(args, 5)
    ident = require_identifier(args[0])
    region = require_identifier(args[1])
    segment = require_identifier(args[2])
    product = require_identifier(args[3])
    quota = parse_int(args[4], 0, MAX_MONEY)
    if store.has(ident):
        raise InputError("EXISTS")
    if store.size() >= MAX_TERRITORIES:
        raise InputError("ARG")
    territory = Territory(ident, region, segment, product, quota)
    if not store.insert(territory):
        raise InputError("ARG")
    history.push(Entry("ADD", ident))
    return "OK ADD " + ident


def assign(store, history, args):
    require_arity(args, 2)
    ident = require_identifier(args[0])
    rep = require_identifier(args[1])
    territory = _lookup(store, ident)
    history.push(Entry("ASSIGN", ident, old_rep=territory.rep))
    territory.rep = rep
    return "OK ASSIGN " + ident + " " + rep


def update(store, history, args):
    require_arity(args, 2)
    ident = require_identifier(args[0])
    quota = parse_int(args[1], 0, MAX_MONEY)
    territory = _lookup(store, ident)
    history.push(Entry("UPDATE", ident, old_quota=territory.quota))
    territory.quota = quota
    return "OK UPDATE " + ident + " " + str(quota)


def record(store, history, args):
    require_arity(args, 3)
    ident = require_identifier(args[0])
    revenue_delta = parse_int(args[1], 0, MAX_MONEY)
    customer_delta = parse_int(args[2], 0, MAX_MONEY)
    territory = _lookup(store, ident)
    if territory.revenue + revenue_delta > MAX_MONEY:
        raise InputError("ARG")
    if territory.customers + customer_delta > MAX_MONEY:
        raise InputError("ARG")
    history.push(Entry("RECORD", ident, old_revenue=territory.revenue,
                       old_customers=territory.customers))
    territory.touch(revenue_delta, customer_delta)
    return "OK RECORD " + ident + " " + str(territory.revenue) + " " + str(territory.customers)


def delete(store, history, args):
    require_arity(args, 1)
    ident = require_identifier(args[0])
    territory = _lookup(store, ident)
    snapshot = territory.clone()
    store.erase(ident)
    history.push(Entry("DELETE", ident, snapshot=snapshot))
    return "OK DELETE " + ident


def undo(store, history):
    entry = history.pop()
    if entry is None:
        raise InputError("EMPTY_HISTORY")
    if entry.kind == "ADD":
        store.erase(entry.id)
    elif entry.kind == "DELETE":
        store.insert(entry.snapshot)
    elif entry.kind == "ASSIGN":
        territory = store.get(entry.id)
        if territory is not None:
            territory.rep = entry.old_rep
    elif entry.kind == "UPDATE":
        territory = store.get(entry.id)
        if territory is not None:
            territory.quota = entry.old_quota
    elif entry.kind == "RECORD":
        territory = store.get(entry.id)
        if territory is not None:
            territory.revenue = entry.old_revenue
            territory.customers = entry.old_customers
    return "OK UNDO " + entry.kind + " " + entry.id
