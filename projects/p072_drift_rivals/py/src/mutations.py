"""State transitions for runs and upgrades, with clamped invariants."""

from parser import tdiv


def simulate_run(world, car, speed, entry, drift):
    score = 0
    damage = car.damage
    grip = car.grip
    power = car.power
    links = 0
    for i in range(world.segments):
        curve = (world.base * 31 + i * 17) % 100
        if curve < entry:
            flow = curve
        else:
            flow = -curve
        control = grip * 3 + power + entry // 4 - drift // 3 - damage // 2
        linked = drift >= 40 and curve >= 20
        if linked:
            mult = 10000 + 250 * i
            if mult > 30000:
                mult = 30000
            links += 1
        else:
            mult = 10000
        seg = tdiv(speed * control * mult, 10000)
        if flow < 0:
            cut = tdiv(seg * (-flow), 200)
            seg = seg - cut
        score += seg
        damage += drift // 10 + max(0, curve - entry) // 8
        if damage > 100:
            damage = 100
        if damage < 0:
            damage = 0
    car.damage = damage
    car.runs += 1
    world.runs += 1
    if score > car.best:
        car.best = score
    combo = 10000 + 250 * links
    if combo > 30000:
        combo = 30000
    return {"score": score, "best": car.best, "damage": damage,
            "combo": combo, "links": links}


def apply_upgrade(car, grip_delta, power_delta):
    grip = car.grip + grip_delta
    power = car.power + power_delta
    if grip < 1:
        grip = 1
    if grip > 100:
        grip = 100
    if power < 1:
        power = 1
    if power > 100:
        power = 100
    car.grip = grip
    car.power = power
    return car
