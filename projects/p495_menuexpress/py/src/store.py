"""Core entity tables, capacity limits and lookup helpers."""

MAX_REST = 48
MAX_DISH = 128
MAX_MENU = 32
MAX_LINE = 24
MAX_QTY = 99


def new_state():
    return {"rest": [], "dish": [], "menu": []}


def find_rest(st, rid):
    for row in st["rest"]:
        if row["id"] == rid:
            return row
    return None


def find_dish(st, did):
    for row in st["dish"]:
        if row["id"] == did:
            return row
    return None


def find_menu(st, mid):
    for row in st["menu"]:
        if row["id"] == mid:
            return row
    return None


def find_line(menu, did):
    for row in menu["lines"]:
        if row["did"] == did:
            return row
    return None


def menu_items(menu):
    total = 0
    for row in menu["lines"]:
        total += row["qty"]
    return total


def menu_subtotal(st, menu):
    total = 0
    for row in menu["lines"]:
        dish = find_dish(st, row["did"])
        if dish is not None:
            total += dish["price"] * row["qty"]
    return total


def dish_count_of(st, rid):
    total = 0
    for row in st["dish"]:
        if row["rid"] == rid:
            total += 1
    return total
