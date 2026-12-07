from analytics import crop_value, market_price
from parser import GOODS, CROPS


def sort_crops(items):
    ordered = sorted(items, key=lambda item: (-item["value"], item["id"]))
    return ordered


def sort_goods(items):
    ordered = sorted(items, key=lambda item: (-item["value"], item["name"]))
    return ordered


def best_crop(farm):
    if not farm.crops:
        return None
    choice = None
    choice_value = -1
    for crop in farm.crops:
        value = crop_value(farm, crop)
        if value > choice_value:
            choice = crop
            choice_value = value
        elif value == choice_value and crop["id"] < choice["id"]:
            choice = crop
    return {"crop": choice, "value": choice_value}


def top_good(farm):
    choice = -1
    choice_value = -1
    for good in range(len(GOODS)):
        value = farm.stock[good] * market_price(farm, good)
        if value > choice_value:
            choice = good
            choice_value = value
        elif value == choice_value and choice >= 0 and GOODS[good] < GOODS[choice]:
            choice = good
    if choice < 0 or farm.stock[choice] <= 0:
        return None
    return {"good": choice, "qty": farm.stock[choice], "value": choice_value}


def rank_lines(farm):
    lines = []
    best = best_crop(farm)
    if best is None:
        lines.append("BEST CROP NONE")
    else:
        crop = best["crop"]
        lines.append("BEST CROP kind=%s id=%d value=%d" % (
            CROPS[crop["kind"]], crop["id"], best["value"]))
    top = top_good(farm)
    if top is None:
        lines.append("BEST GOOD NONE")
    else:
        lines.append("BEST GOOD name=%s qty=%d value=%d" % (
            GOODS[top["good"]], top["qty"], top["value"]))
    return lines
