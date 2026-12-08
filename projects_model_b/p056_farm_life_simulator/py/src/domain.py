"""Domain entities, constant tables and integer market pricing."""

MAX_PLOTS = 6
MAX_PENS = 6
FEED_UNIT_COST = 5

# name -> (seed_cost, grow_need, base_price, harvest_yield)
CROP_TABLE = {
    "barley": (40, 2, 80, 6),
    "wheat": (60, 3, 120, 5),
    "corn": (110, 5, 220, 8),
    "pumpkin": (180, 7, 400, 4),
}
# name -> (buy_cost, feed_per_tick, base_price, yield, product)
ANIMAL_TABLE = {
    "chicken": (120, 1, 90, 3, "egg"),
    "goat": (240, 1, 160, 4, "goatmilk"),
    "cow": (360, 2, 250, 5, "milk"),
}

SEASONS = ("spring", "summer", "autumn", "winter")
SEASON_BPS = (100, 92, 118, 130)
WEATHER_NAMES = ("sunny", "cloudy", "rain", "storm")
WEATHER_BPS = (105, 100, 88, 75)
WEATHER_STEPS = (2, 1, 1, 0)


def item_base_price(item):
    """Look up the unadjusted market base price for a crop or animal product."""
    if item in CROP_TABLE:
        return CROP_TABLE[item][2]
    if item in ANIMAL_TABLE:
        return ANIMAL_TABLE[item][2]
    for entry in ANIMAL_TABLE.values():
        if entry[4] == item:
            return entry[2]
    return None


def season_of(tick):
    """Return (season name, season basis points) for a tick."""
    index = (tick // 12) % 4
    return SEASONS[index], SEASON_BPS[index]


def weather_of(tick):
    """Return (weather name, basis points, growth step) for a tick."""
    raw = ((tick * 7) + 5) % 10
    if raw <= 3:
        index = 0
    elif raw <= 6:
        index = 1
    elif raw <= 8:
        index = 2
    else:
        index = 3
    return WEATHER_NAMES[index], WEATHER_BPS[index], WEATHER_STEPS[index]


def unit_price(item, tick):
    """Deterministic integer market price: base x season bps x weather bps."""
    base = item_base_price(item)
    if base is None:
        return None
    _, season_bps = season_of(tick)
    _, weather_bps, _ = weather_of(tick)
    price = (base * season_bps) // 100
    price = (price * weather_bps) // 100
    return price if price >= 1 else 1


def crop_cost(crop):
    return CROP_TABLE[crop][0]


def animal_cost(animal):
    return ANIMAL_TABLE[animal][0]


def new_plot(index):
    """Build an empty plot slot."""
    return {"id": index, "crop": "", "progress": 0}


def new_pen(index):
    """Build an empty pen slot."""
    return {"id": index, "animal": "", "feed": 0, "produced": 0, "starved": 0}
