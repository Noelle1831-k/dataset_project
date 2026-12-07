from parser import GOODS, SEASONS, WEATHERS
from store import ANIMAL_COST, ANIMAL_RATE, CROP_GROW, CROP_YIELD, Farm

GOOD_BASE = (3, 4, 5, 6, 9, 7)
SEASON_BASIS = (
    (10000, 9000, 11000, 10000, 9500, 10500),
    (9500, 10500, 10000, 9500, 9000, 11000),
    (11000, 10000, 9000, 10500, 10000, 9500),
    (12000, 11500, 10500, 11000, 12000, 10000),
)
WEATHER_BASIS = (10000, 10000, 9500, 11500)


def weather_data(day):
    return WEATHERS[day % len(WEATHERS)]


def market_price(farm, good):
    season = farm.season
    weather = weather_data(farm.day)
    weather_idx = WEATHERS.index(weather)
    total = GOOD_BASE[good] * SEASON_BASIS[season][good]
    total = total * WEATHER_BASIS[weather_idx]
    price = total // 100000000
    return price if price > 0 else 1


def demand_basis(farm, good):
    return SEASON_BASIS[farm.season][good]


def crop_value(farm, crop):
    kind = crop["kind"]
    return crop["qty"] * CROP_YIELD[kind] * market_price(farm, kind)


def stock_value(farm):
    total = 0
    for good in range(len(GOODS)):
        total += farm.stock[good] * market_price(farm, good)
    return total


def animal_value(farm):
    total = 0
    for animal in farm.animals:
        total += ANIMAL_COST[animal["kind"]] * animal["qty"]
    return total


def net_worth(farm):
    return farm.cash + stock_value(farm) + animal_value(farm)


def growth_label(crop):
    return "READY" if crop["age"] >= CROP_GROW[crop["kind"]] else "GROWING"


def stats_text(farm):
    stock_units = sum(farm.stock)
    lines = []
    line = "STATS day=%d cash=%d energy=%d xp=%d level=%d" % (
        farm.day, farm.cash, farm.energy, farm.xp, farm.level())
    lines.append(line)
    line = "FARM crops=%d animals=%d stock_units=%d net_worth=%d" % (
        len(farm.crops), sum(a["qty"] for a in farm.animals), stock_units, net_worth(farm))
    lines.append(line)
    line = "TOTALS harvested=%d sold=%d earned=%d" % (
        farm.total_harvested, farm.total_sold, farm.total_earned)
    lines.append(line)
    return lines
