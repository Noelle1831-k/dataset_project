"""Deterministic multi-key ordering and top-K ranking of rooms."""

import parser


def bps_key(room):
    return (-room.bps(), room.id)


def rank_rooms(rooms):
    return sorted(rooms, key=bps_key)


def rank_line(store, parts):
    if len(parts) != 2:
        return "ERR ARG"
    limit = parser.parse_int(parts[1], 1, 1000)
    if limit is None:
        return "ERR RANGE"
    ordered = rank_rooms(store.rooms())
    shown = ordered[:limit]
    lines = ["RANK " + str(len(shown))]
    position = 0
    for room in shown:
        position += 1
        lines.append(str(position) + " " + room.id + " " + room.zone + " " + str(room.bps()))
    return "\n".join(lines)
