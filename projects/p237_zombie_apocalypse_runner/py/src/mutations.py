"""State transitions for init, move, act, step and extract commands."""

from parser import ParseError, parse_action, parse_id, parse_zone, require
from store import CHARS, ZONE_COUNT


def total_score(world):
    """Sum the score of every survivor still tracked in the world."""
    total = 0
    for s in world.survivors:
        total += s.score
    return total


def cmd_init(world, tokens):
    """Create a survivor from a character template at a given zone."""
    require(tokens, 4)
    sid = parse_id(tokens[1])
    char = tokens[2].upper()
    if char not in CHARS:
        raise ParseError("CHAR")
    zone = parse_zone(tokens[3])
    survivor = world.create(sid, char, zone)
    return "OK %s %d %d %d" % (survivor.sid, survivor.zone,
                               survivor.hp, survivor.stam)


def cmd_move(world, tokens):
    """Sprint to another zone, paying stamina and collecting supplies."""
    require(tokens, 3)
    sid = parse_id(tokens[1])
    zone = parse_zone(tokens[2])
    s = world.find(sid)
    if not s.alive:
        raise ParseError("DEAD")
    dz = abs(zone - s.zone)
    if dz > 3:
        raise ParseError("RANGE")
    if dz == 0:
        cost = 2
    elif s.char == "RUNNER":
        cost = dz * 3 + 5
    else:
        cost = dz * 4 + 8
    if s.stam < cost:
        raise ParseError("STAM")
    s.stam -= cost
    s.zone = zone
    found = (zone * 7 + world.tick * 3) % 9 + 1
    s.supply += found
    threat = world.threat[zone]
    if threat > s.deff + 3:
        s.take_damage((threat - s.deff) // 3)
    return "MOVE %s %d %d %d %d" % (s.sid, s.zone, s.stam, s.hp, s.supply)


def resolve_attack(world, s):
    """Duel the zone threat: win grants score, loss costs hp."""
    threat = world.threat[s.zone]
    power = s.atk + s.supply // 10 + (world.tick % 3)
    if power >= threat:
        s.score += threat * 8 + 20
        s.supply += 4
        world.threat[s.zone] = threat // 2
    else:
        s.take_damage(threat - power)
        s.score += 4
        world.threat[s.zone] = threat + 2
    return world.threat[s.zone]


def cmd_act(world, tokens):
    """Perform one of the four runner actions in the current zone."""
    require(tokens, 3)
    sid = parse_id(tokens[1])
    action = parse_action(tokens[2])
    s = world.find(sid)
    if not s.alive:
        raise ParseError("DEAD")
    if action == "ATTACK":
        s.spend(10)
        resolve_attack(world, s)
    elif action == "EVADE":
        s.spend(12)
        world.threat[s.zone] = world.threat[s.zone] // 2
        s.score += 3
        if s.char == "RUNNER":
            s.score += 2
    elif action == "SCAVENGE":
        s.spend(6)
        gain = (s.zone * 11 + world.tick * 7) % 13 + 2
        if s.char == "SCOUT":
            gain = gain * 2
        s.supply += gain
        s.score += 1
    elif action == "REST":
        s.regen(15)
        if s.supply > 0:
            s.supply -= 1
            s.heal(2)
    return "ACT %s %s %d %d %d %d" % (s.sid, action, s.score, s.hp,
                                      s.supply, world.threat[s.zone])


def cmd_step(world, tokens):
    """Advance the world one tick: threat grows, stamina and supply drift."""
    require(tokens, 1)
    world.tick += 1
    for s in world.survivors:
        if not s.alive:
            continue
        s.regen(6)
        zone = s.zone
        world.threat[zone] += (world.tick % 4) + 1
        if world.threat[zone] > s.deff:
            s.take_damage((world.threat[zone] - s.deff) // 4)
        if s.supply > 0:
            s.supply -= s.supply // 20
    return "TICK %d %d %d" % (world.tick, world.alive_count(), total_score(world))


def cmd_extract(world, tokens):
    """Evacuate an alive survivor, banking their score as escaped."""
    require(tokens, 2)
    sid = parse_id(tokens[1])
    s = world.find(sid)
    if not s.alive:
        raise ParseError("DEAD")
    world.remove(sid)
    world.escaped += s.score
    return "EXTRACT %s %d %d" % (sid, s.score, world.escaped)
