"""Game entities, capacity rules and deterministic planet metadata."""


class Ship:
    def __init__(self, ship_id, planet, attack, hull, fuel):
        self.id = ship_id
        self.planet = planet
        self.attack = attack
        self.hull = hull
        self.fuel = fuel
        self.kills = 0
        self.alive = 1

    def snapshot(self):
        return {
            "id": self.id,
            "planet": self.planet,
            "attack": self.attack,
            "hull": self.hull,
            "fuel": self.fuel,
            "kills": self.kills,
            "alive": self.alive,
        }


class GameState:
    def __init__(self, planets):
        self.planet_count = planets
        self.ships = []
        self.initialized = True

    def capacity(self):
        return self.planet_count * 8

    def clone(self):
        copy = GameState(self.planet_count)
        copy.ships = []
        for ship in self.ships:
            item = Ship(ship.id, ship.planet, ship.attack, ship.hull, ship.fuel)
            item.kills = ship.kills
            item.alive = ship.alive
            copy.ships.append(item)
        return copy


def create_state(planet_count):
    return GameState(planet_count)


def planet_value(planet, planet_count):
    if planet_count <= 0:
        return 0
    p = planet
    return ((p * p + 3 * p + 7) % 11) + 1


def find_ship(state, ship_id):
    for ship in state.ships:
        if ship.id == ship_id:
            return ship
    return None


def alive_count(state):
    total = 0
    for ship in state.ships:
        if ship.alive:
            total += 1
    return total


def add_ship(state, ship):
    state.ships.append(ship)


def ship_ids_at(state, planet):
    ids = []
    for ship in state.ships:
        if ship.alive and ship.planet == planet:
            ids.append(ship.id)
    ids.sort()
    return ids
