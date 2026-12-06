"""State transitions: spawn, loot, move, zone shrink, attack, squad."""

try:
    from . import parser
    from . import store
    from . import history
except ImportError:
    import parser
    import store
    import history

ZONE_TICK_DAMAGE = 5
ZONE_SHRINK_DAMAGE = 7


def do_spawn(a, args):
    if parser.need_args(args, 5) is False:
        return parser.bad_args()
    pid = parser.parse_id(args[0])
    x = parser.parse_int(args[1])
    y = parser.parse_int(args[2])
    hp = parser.parse_int(args[3])
    squad = parser.parse_id(args[4])
    if pid is None or squad is None:
        return parser.bad_args()
    if x is None or y is None or hp is None:
        return parser.bad_args()
    if not store.has_arena(a):
        return parser.err("NO_INIT")
    if store.has_player(a, pid):
        return parser.err("DUP_ID")
    if not store.in_bounds(a, x, y):
        return parser.err("RANGE")
    if hp < 1 or hp > 100:
        return parser.err("RANGE")
    history.record(a)
    a["players"][pid] = store.new_player(pid, x, y, hp, squad)
    return "OK SPAWN " + pid


def do_loot(a, args):
    if len(args) != 3:
        return parser.bad_args()
    pid = parser.parse_id(args[0])
    kind = args[1].lower()
    tier = parser.parse_int(args[2])
    if pid is None or tier is None:
        return parser.bad_args()
    if kind != "weapon" and kind != "vest":
        return parser.bad_args()
    limit = 3 if kind == "weapon" else 2
    if tier < 0 or tier > limit:
        return parser.err("RANGE")
    if not store.has_arena(a):
        return parser.err("NO_INIT")
    p = store.get_player(a, pid)
    if p is None:
        return parser.err("NO_PLAYER")
    cur = p[kind]
    if tier <= cur:
        return "OK LOOT " + pid + " " + str(cur)
    history.record(a)
    p[kind] = tier
    return "OK LOOT " + pid + " " + str(tier)


def do_move(a, args):
    if len(args) != 3:
        return parser.bad_args()
    pid = parser.parse_id(args[0])
    dx = parser.parse_int(args[1])
    dy = parser.parse_int(args[2])
    if pid is None or dx is None or dy is None:
        return parser.bad_args()
    if not store.has_arena(a):
        return parser.err("NO_INIT")
    p = store.get_player(a, pid)
    if p is None:
        return parser.err("NO_PLAYER")
    history.record(a)
    top = a["n"] - 1
    p["x"] = store.clamp(p["x"] + dx, 0, top)
    p["y"] = store.clamp(p["y"] + dy, 0, top)
    if not store.in_zone(a, p["x"], p["y"]):
        p["hp"] -= ZONE_TICK_DAMAGE
        if p["hp"] < 0:
            p["hp"] = 0
    if p["hp"] == 0:
        store.remove_player(a, pid)
        return "OK MOVE " + pid + " " + str(p["x"]) + " " + str(p["y"]) + " 0"
    return "OK MOVE " + pid + " " + str(p["x"]) + " " + str(p["y"]) + " " + str(p["hp"])


def do_zone(a, args):
    if len(args) != 0:
        return parser.bad_args()
    if not store.has_arena(a):
        return parser.err("NO_INIT")
    history.record(a)
    nw = a["zw"] // 2
    if nw < 2:
        nw = 2
    nh = a["zh"] // 2
    if nh < 2:
        nh = 2
    a["zw"] = nw
    a["zh"] = nh
    store.zone_damage(a, ZONE_SHRINK_DAMAGE)
    return "OK ZONE " + str(nw) + " " + str(nh) + " " + str(store.count_alive(a))


def do_attack(a, args):
    if len(args) != 2:
        return parser.bad_args()
    aid = parser.parse_id(args[0])
    tid = parser.parse_id(args[1])
    if aid is None or tid is None:
        return parser.bad_args()
    if not store.has_arena(a):
        return parser.err("NO_INIT")
    if aid == tid:
        return parser.err("SELF")
    att = store.get_player(a, aid)
    tgt = store.get_player(a, tid)
    if att is None or tgt is None:
        return parser.err("NO_PLAYER")
    if store.chebyshev(att, tgt) > 1:
        return parser.err("RANGE")
    history.record(a)
    dmg = 8 + 3 * att["weapon"] - 2 * tgt["vest"]
    if dmg < 1:
        dmg = 1
    tgt["hp"] -= dmg
    if tgt["hp"] < 0:
        tgt["hp"] = 0
    alive = store.count_alive(a)
    if tgt["hp"] == 0:
        att["kills"] += 1
        a["kills"] += 1
        store.remove_player(a, tid)
    alive = store.count_alive(a)
    return ("OK ATTACK " + aid + " " + tid + " " + str(dmg) + " " +
            str(tgt["hp"]) + " " + str(alive))


def do_squad(a, args):
    if len(args) != 2:
        return parser.bad_args()
    pid = parser.parse_id(args[0])
    name = parser.parse_id(args[1])
    if pid is None or name is None:
        return parser.bad_args()
    if not store.has_arena(a):
        return parser.err("NO_INIT")
    p = store.get_player(a, pid)
    if p is None:
        return parser.err("NO_PLAYER")
    history.record(a)
    p["squad"] = name
    return "OK SQUAD " + pid + " " + name
