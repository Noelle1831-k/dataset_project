import parser
import store


def _render(rooms):
    lines = []
    for room in rooms:
        lines.append(
            "ROOM " + room.rid + " " + str(room.depth) + " " + str(room.threat)
            + " " + str(room.reward) + " " + store.STATUS_NAMES[room.status]
        )
    lines.append("COUNT " + str(len(rooms)))
    return lines


def query_rooms(game, args):
    if not game.ready:
        return ["ERR STATE"]
    if len(args) == 0:
        return ["ERR SYNTAX"]
    mode = args[0]
    selected = []
    if mode == "ALL" and len(args) == 1:
        selected = game.rooms
    elif mode == "STATUS" and len(args) == 2:
        wanted = args[1].lower()
        if wanted == "all":
            selected = game.rooms
        elif parser.valid_status(wanted):
            status = store.STATUS_NAMES.index(wanted)
            selected = [room for room in game.rooms if room.status == status]
        else:
            return ["ERR DOMAIN"]
    elif mode == "DEPTH" and len(args) == 3:
        try:
            low = parser.parse_int(args[1])
            high = parser.parse_int(args[2])
        except ValueError:
            return ["ERR SYNTAX"]
        if low < 1 or high > 100 or low > high:
            return ["ERR DOMAIN"]
        selected = [room for room in game.rooms if low <= room.depth <= high]
    elif mode == "PREFIX" and len(args) == 2:
        if not parser.is_identifier(args[1]):
            return ["ERR SYNTAX"]
        selected = [room for room in game.rooms if room.rid.startswith(args[1])]
    else:
        return ["ERR SYNTAX"]
    return _render(selected)
