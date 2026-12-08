"""Stateful race operations, policy rules and deterministic tick simulation."""
from domain import (
    ACTIVE, FINISHED, finish_bonus, mode_energy_cost, obstacle_loss, tick_delta,
)


def apply_strategy(car, mode, aggression):
    """Update a live car's mode and aggression, rejecting finished racers."""
    if car.status != ACTIVE:
        return "STATE"
    car.mode = mode
    car.aggression = aggression
    return None


def _update_car(state, car, index, tick, events):
    """Advance one active car and append its ordered event lines."""
    total_distance = state.config.total_distance()
    stall = False
    cost = mode_energy_cost(car.mode)
    if car.energy < cost:
        car.energy = 0
        stall = True
    else:
        car.energy -= cost

    delta = tick_delta(car, state.config, tick)
    if stall:
        delta //= 2
        events.append("EVENT id=%s kind=STALL" % car.cid)

    if (tick + index) % 6 == 0:
        loss = obstacle_loss(car)
        applied = loss if delta > loss else delta - 1
        delta = delta - loss if delta > loss else 1
        events.append("EVENT id=%s kind=OBSTACLE loss=%d" % (car.cid, applied))

    if car.mode == "ATTACK" and car.aggression >= 50 and car.boost >= 20 and tick % 4 == 0:
        gain = 5 + car.boost // 10
        delta += gain
        events.append("EVENT id=%s kind=BOOST gain=%d" % (car.cid, gain))

    car.dist += delta
    car.score += delta // 2
    new_lap = min(state.config.laps, car.dist // state.config.track)
    if new_lap > car.lap:
        lap_gain = 100 * (new_lap - car.lap)
        car.score += lap_gain
        car.energy = min(100, car.energy + 15)
        events.append("EVENT id=%s kind=LAP lap=%d gain=%d" % (car.cid, new_lap, lap_gain))
    car.lap = new_lap
    return car.dist >= total_distance


def run_steps(state, count, emit):
    """Advance ``count`` ticks and emit TICK, EVENT, FINISH, CAR and END lines."""
    total_distance = state.config.total_distance()
    for _ in range(count):
        state.tick += 1
        tick = state.tick
        events = []
        updated = []
        finishers = []
        for index, car in enumerate(state.cars):
            if car.status != ACTIVE:
                continue
            reached = _update_car(state, car, index, tick, events)
            updated.append(car)
            if reached:
                finishers.append(car)
        finishers.sort(key=lambda item: (-item.dist, item.cid))
        finish_events = []
        for car in finishers:
            car.status = FINISHED
            state.finish_order.append(car.cid)
            car.finish_pos = len(state.finish_order)
            bonus = finish_bonus(car.finish_pos)
            car.score += bonus
            finish_events.append(
                "EVENT id=%s kind=FINISH pos=%d bonus=%d"
                % (car.cid, car.finish_pos, bonus)
            )
        emit("TICK t=%d" % tick)
        for line in events:
            emit(line)
        for line in finish_events:
            emit(line)
        for car in updated:
            pos = " pos=%d" % car.finish_pos if car.status == FINISHED else ""
            emit(
                "CAR id=%s dist=%d lap=%d energy=%d score=%d status=%s%s"
                % (car.cid, car.dist, car.lap, car.energy, car.score, car.status, pos)
            )
        active = sum(1 for car in state.cars if car.status == ACTIVE)
        finished = len(state.finish_order)
        emit("END t=%d active=%d finished=%d total=%d" % (tick, active, finished, total_distance))
