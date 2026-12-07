"""Catalog entities, vocabularies and the integer scoring rule."""

from lexer import is_id, to_int, pick_enum

KINDS = ("animal", "plant")
HABITATS = ("desert", "forest", "grassland", "pond", "reef", "tundra")
WEATHERS = ("cloudy", "foggy", "rainy", "sunny")

MAX_SPECIES = 1024
MAX_OBS = 2048
MAX_JOURNAL = 2048
MAX_LEADERBOARD = 50

COUNT_LOW, COUNT_HIGH = 1, 99
CONF_LOW, CONF_HIGH = 0, 100
RARITY_LOW, RARITY_HIGH = 1, 5
RARE_RARITY = 4


class Species:
    """A catalogued plant or animal with a rarity tier."""

    __slots__ = ("sid", "name", "kind", "habitat", "rarity")

    def __init__(self, sid, name, kind, habitat, rarity):
        self.sid = sid
        self.name = name
        self.kind = kind
        self.habitat = habitat
        self.rarity = rarity

    def clone(self):
        return Species(self.sid, self.name, self.kind, self.habitat, self.rarity)


class Observation:
    """One scored field sighting tied to a catalogued species."""

    __slots__ = ("oid", "sid", "count", "conf", "weather", "points")

    def __init__(self, oid, sid, count, conf, weather, points):
        self.oid = oid
        self.sid = sid
        self.count = count
        self.conf = conf
        self.weather = weather
        self.points = points

    def clone(self):
        return Observation(self.oid, self.sid, self.count, self.conf,
                           self.weather, self.points)


def score_points(rarity, count, conf):
    """Integer score: rarity * count * confidence floored over 100."""
    return (rarity * count * conf) // 100


def build_species(kv):
    """Validate raw fields into a Species, or None when out of bounds."""
    required = {"sid", "name", "kind", "habitat", "rarity"}
    if set(kv.keys()) != required:
        return None
    if not is_id(kv["sid"]) or not is_id(kv["name"]):
        return None
    kind = pick_enum(kv["kind"], KINDS)
    habitat = pick_enum(kv["habitat"], HABITATS)
    if kind is None or habitat is None:
        return None
    ok, rarity = to_int(kv["rarity"], RARITY_LOW, RARITY_HIGH)
    if not ok:
        return None
    return Species(kv["sid"], kv["name"], kind, habitat, rarity)


def build_observation(kv, species):
    """Validate raw fields into an unscored Observation, or None."""
    required = {"oid", "sid", "count", "conf", "weather"}
    if set(kv.keys()) != required:
        return None
    if not is_id(kv["oid"]) or species is None:
        return None
    weather = pick_enum(kv["weather"], WEATHERS)
    if weather is None:
        return None
    ok_count, count = to_int(kv["count"], COUNT_LOW, COUNT_HIGH)
    ok_conf, conf = to_int(kv["conf"], CONF_LOW, CONF_HIGH)
    if not ok_count or not ok_conf:
        return None
    return Observation(kv["oid"], species.sid, count, conf, weather,
                       score_points(species.rarity, count, conf))
