"""Kingdom entities and the insertion ordered repository."""

class Kingdom:
    """One realm with resource stores, buildings, army and research levels."""

    def __init__(self, kid, gold, food, wood, stone):
        self.kid = kid
        self.gold = gold
        self.food = food
        self.wood = wood
        self.stone = stone
        self.turn = 0
        self.territory = 1
        self.farms = 0
        self.mines = 0
        self.lumberyards = 0
        self.barracks = 0
        self.walls = 0
        self.infantry = 0
        self.archer = 0
        self.cavalry = 0
        self.agriculture = 0
        self.metallurgy = 0
        self.logistics = 0

    def army(self):
        return self.infantry + self.archer + self.cavalry

    def buildings(self):
        return self.farms + self.mines + self.lumberyards + self.barracks + self.walls

    def techs(self):
        return self.agriculture + self.metallurgy + self.logistics

    def army_cap(self):
        return 20 + 10 * self.barracks + 5 * self.walls + 5 * self.logistics

    def clone(self):
        other = Kingdom(self.kid, self.gold, self.food, self.wood, self.stone)
        other.turn = self.turn
        other.territory = self.territory
        other.farms = self.farms
        other.mines = self.mines
        other.lumberyards = self.lumberyards
        other.barracks = self.barracks
        other.walls = self.walls
        other.infantry = self.infantry
        other.archer = self.archer
        other.cavalry = self.cavalry
        other.agriculture = self.agriculture
        other.metallurgy = self.metallurgy
        other.logistics = self.logistics
        return other

    def building_count(self, name):
        if name == "farm":
            return self.farms
        if name == "mine":
            return self.mines
        if name == "lumberyard":
            return self.lumberyards
        if name == "barracks":
            return self.barracks
        if name == "wall":
            return self.walls
        return 0

    def add_building(self, name, qty):
        if name == "farm":
            self.farms += qty
        elif name == "mine":
            self.mines += qty
        elif name == "lumberyard":
            self.lumberyards += qty
        elif name == "barracks":
            self.barracks += qty
        elif name == "wall":
            self.walls += qty

    def unit_count(self, name):
        if name == "infantry":
            return self.infantry
        if name == "archer":
            return self.archer
        if name == "cavalry":
            return self.cavalry
        return 0

    def add_units(self, name, qty):
        if name == "infantry":
            self.infantry += qty
        elif name == "archer":
            self.archer += qty
        elif name == "cavalry":
            self.cavalry += qty

    def remove_units(self, name, qty):
        if qty <= 0:
            return 0
        have = self.unit_count(name)
        if qty > have:
            qty = have
        if name == "infantry":
            self.infantry -= qty
        elif name == "archer":
            self.archer -= qty
        elif name == "cavalry":
            self.cavalry -= qty
        return qty


class Store:
    """Repository preserving creation order for deterministic multi-realm scans."""

    def __init__(self):
        self.items = {}
        self.order = []

    def has(self, kid):
        return kid in self.items

    def get(self, kid):
        return self.items.get(kid)

    def count(self):
        return len(self.order)

    def add(self, kingdom):
        if kingdom.kid in self.items:
            return False
        self.items[kingdom.kid] = kingdom
        self.order.append(kingdom.kid)
        return True

    def remove(self, kid):
        if kid not in self.items:
            return False
        del self.items[kid]
        self.order.remove(kid)
        return True

    def all(self):
        result = []
        for kid in self.order:
            result.append(self.items[kid])
        return result

    def snapshot(self):
        realms = []
        for kid in self.order:
            realms.append(self.items[kid].clone())
        return (self.order[:], realms)

    def restore(self, snap):
        order, realms = snap
        self.items = {}
        self.order = []
        for realm in realms:
            copier = realm.clone()
            self.items[copier.kid] = copier
            self.order.append(copier.kid)
        self.order = order[:]
