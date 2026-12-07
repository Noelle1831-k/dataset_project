"""Create, update and delete transitions with invariant checks."""

import parser
from store import Room


def add_room(store, journal, parts):
    room, err = parser.parse_room_args(parts)
    if err is not None:
        return err
    if store.full():
        return "ERR FULL"
    if store.has(room["id"]):
        return "ERR DUP"
    entity = Room(room["id"], room["zone"], room["capacity"], room["area"])
    store.insert(entity)
    journal.push("add", entity.snapshot(), 0)
    return "OK ADD " + entity.id


def set_occupancy(store, journal, parts):
    rid, occupants, err = parser.parse_occ_args(parts)
    if err is not None:
        return err
    room = store.get(rid)
    if room is None:
        return "ERR NOTFOUND"
    if occupants > room.capacity:
        return "ERR CAP"
    previous = room.occupancy
    if previous == occupants:
        return "OK OCC " + rid + " " + str(occupants)
    journal.push("occ", room.snapshot(), previous)
    room.occupancy = occupants
    return "OK OCC " + rid + " " + str(occupants)


def delete_room(store, journal, parts):
    rid, err = parser.parse_id_args(parts, 2)
    if err is not None:
        return err
    room = store.get(rid)
    if room is None:
        return "ERR NOTFOUND"
    journal.push("del", room.snapshot(), room.occupancy)
    store.drop(rid)
    return "OK DEL " + rid
