import store


def _efficiency(room):
    return room.reward * 10000 // room.threat


def rank_rooms(game, limit):
    if not game.ready:
        return ["ERR STATE"]
    if limit < 1 or limit > 1000:
        return ["ERR DOMAIN"]
    candidates = [room for room in game.rooms if room.status == store.STATUS_CLEARED]
    candidates.sort(key=lambda room: (-_efficiency(room), -room.reward, room.threat, room.rid))
    picked = candidates[:limit]
    lines = []
    position = 1
    for room in picked:
        lines.append(
            "RANK " + str(position) + " " + room.rid + " " + str(_efficiency(room))
            + " " + str(room.reward) + " " + str(room.threat)
        )
        position += 1
    lines.append("COUNT " + str(len(picked)))
    return lines
