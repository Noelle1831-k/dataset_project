from analytics import crop_value, demand_basis, growth_label, market_price
from parser import ANIMALS, CROPS, GOODS, WEATHERS
from ranking import best_crop, sort_crops, sort_goods
from store import ANIMAL_INTERVAL, ANIMAL_MATURE, ANIMAL_PRODUCT, CROP_GROW


def query_crops(farm, mode):
    items = []
    for crop in farm.crops:
        status = growth_label(crop)
        if mode and mode != status:
            continue
        items.append({
            "id": crop["id"], "kind": crop["kind"], "qty": crop["qty"],
            "age": crop["age"], "grow": CROP_GROW[crop["kind"]],
            "value": crop_value(farm, crop), "status": status,
        })
    if not items:
        return ["CROPS EMPTY"]
    lines = []
    for item in sort_crops(items):
        lines.append("CROP id=%d kind=%s qty=%d age=%d grow=%d value=%d status=%s" % (
            item["id"], CROPS[item["kind"]], item["qty"], item["age"],
            item["grow"], item["value"], item["status"]))
    return lines


def query_animals(farm, mode):
    items = []
    for animal in farm.animals:
        kind = animal["kind"]
        status = "PRODUCING" if animal["age"] >= ANIMAL_MATURE[kind] else "YOUNG"
        if mode and mode != status:
            continue
        items.append({
            "id": animal["id"], "kind": kind, "qty": animal["qty"],
            "age": animal["age"], "status": status,
        })
    if not items:
        return ["ANIMALS EMPTY"]
    lines = []
    for item in sorted(items, key=lambda a: a["id"]):
        kind = item["kind"]
        lines.append("ANIMAL id=%d kind=%s qty=%d age=%d mature=%d interval=%d product=%s status=%s" % (
            item["id"], ANIMALS[kind], item["qty"], item["age"],
            ANIMAL_MATURE[kind], ANIMAL_INTERVAL[kind],
            GOODS[ANIMAL_PRODUCT[kind]], item["status"]))
    return lines


def query_inventory(farm):
    items = []
    for good in range(len(GOODS)):
        qty = farm.stock[good]
        if qty > 0:
            price = market_price(farm, good)
            items.append({"name": GOODS[good], "qty": qty, "price": price,
                          "value": qty * price})
    if not items:
        return ["INVENTORY EMPTY"]
    lines = []
    for item in sort_goods(items):
        lines.append("GOOD name=%s qty=%d price=%d value=%d" % (
            item["name"], item["qty"], item["price"], item["value"]))
    return lines


def query_market(farm):
    lines = []
    for good in range(len(GOODS)):
        lines.append("MARKET %s price=%d demand=%d" % (
            GOODS[good], market_price(farm, good), demand_basis(farm, good)))
    return lines
