"""Stateful MenuExpress operations and domain policy enforcement."""
from domain import MODES, make_dish, make_menu, make_restaurant, quote_build, transition_allowed
from lexer import check_schema, parse_csv, parse_enum, parse_id, parse_int, parse_name


def fail(code):
    """Render one non-fatal protocol error line."""
    return ["ERR " + code]


class OperationEngine:
    """Mutating command handlers backed by a repository and journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, pairs):
        """Create a restaurant after validating every numeric bound."""
        err = check_schema(pairs, ("r", "name", "fee", "min", "eta"))
        if err:
            return fail(err)
        rid, err = parse_id(pairs["r"])
        if err:
            return fail(err)
        name, err = parse_name(pairs["name"])
        if err:
            return fail(err)
        fee, err = parse_int(pairs["fee"], 0, 100000)
        if err:
            return fail(err)
        minimum, err = parse_int(pairs["min"], 0, 100000)
        if err:
            return fail(err)
        eta, err = parse_int(pairs["eta"], 1, 240)
        if err:
            return fail(err)
        if rid in self.repository.restaurants:
            return fail("CONFLICT")
        self.journal.record_register(rid)
        restaurant = make_restaurant(rid, name, fee, minimum, eta)
        self.repository.add_restaurant(restaurant)
        return ["OK REGISTER r=%s fee_cents=%d min_cents=%d eta_min=%d"
                % (rid, fee, minimum, eta)]

    def add_dish(self, pairs):
        """Attach a dish to a registered restaurant."""
        err = check_schema(pairs, ("r", "d", "name", "price", "prep"))
        if err:
            return fail(err)
        rid, err = parse_id(pairs["r"])
        if err:
            return fail(err)
        did, err = parse_id(pairs["d"])
        if err:
            return fail(err)
        name, err = parse_name(pairs["name"])
        if err:
            return fail(err)
        price, err = parse_int(pairs["price"], 1, 100000)
        if err:
            return fail(err)
        prep, err = parse_int(pairs["prep"], 0, 120)
        if err:
            return fail(err)
        if self.repository.get_restaurant(rid) is None:
            return fail("NOT_FOUND")
        if did in self.repository.dishes:
            return fail("CONFLICT")
        self.journal.record_dish(did)
        dish = make_dish(did, rid, name, price, prep)
        self.repository.add_dish(dish)
        count = len(self.repository.dishes_for(rid))
        return ["OK ADD_DISH r=%s d=%s price_cents=%d prep_min=%d dish_count=%d"
                % (rid, did, price, prep, count)]

    def build(self, pairs):
        """Create a DRAFT menu from distinct dishes and an exact quote."""
        err = check_schema(pairs, ("m", "r", "dishes", "mode"))
        if err:
            return fail(err)
        mid, err = parse_id(pairs["m"])
        if err:
            return fail(err)
        rid, err = parse_id(pairs["r"])
        if err:
            return fail(err)
        dish_ids, err = parse_csv(pairs["dishes"], 8)
        if err:
            return fail(err)
        mode, err = parse_enum(pairs["mode"], MODES)
        if err:
            return fail(err)
        restaurant = self.repository.get_restaurant(rid)
        if restaurant is None:
            return fail("NOT_FOUND")
        if self.repository.get_menu(mid) is not None:
            return fail("CONFLICT")
        dishes = []
        for did in dish_ids:
            dish = self.repository.get_dish(did)
            if dish is None or dish.rid != rid:
                return fail("NOT_FOUND")
            dishes.append(dish)
        subtotal, fee, total, eta = quote_build(restaurant, dishes, mode)
        if subtotal < restaurant.min_cents:
            return fail("MIN_ORDER")
        self.journal.record_build(mid)
        menu = make_menu(mid, rid, dish_ids, mode, (subtotal, fee, total, eta))
        self.repository.add_menu(menu)
        return ["OK BUILD m=%s subtotal_cents=%d fee_cents=%d total_cents=%d eta_min=%d status=DRAFT"
                % (mid, subtotal, fee, total, eta)]

    def update(self, pairs):
        """Apply a policy-checked status transition to a menu."""
        err = check_schema(pairs, ("m", "status"), ("slot",))
        if err:
            return fail(err)
        mid, err = parse_id(pairs["m"])
        if err:
            return fail(err)
        target, err = parse_enum(pairs["status"], ("SCHEDULED", "CONFIRMED", "CANCELLED"))
        if err:
            return fail(err)
        slot = -1
        if target == "SCHEDULED":
            if "slot" not in pairs:
                return fail("ARG")
            slot, err = parse_int(pairs["slot"], 0, 1440)
            if err:
                return fail(err)
        elif "slot" in pairs:
            return fail("ARG")
        menu = self.repository.get_menu(mid)
        if menu is None:
            return fail("NOT_FOUND")
        if not transition_allowed(menu.status, target):
            return fail("STATE")
        self.journal.record_update(menu)
        menu.status = target
        menu.slot = slot
        return ["OK UPDATE m=%s status=%s slot=%d eta_min=%d total_cents=%d"
                % (mid, target, slot, menu.eta_min, menu.total_cents)]
