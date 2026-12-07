"""Stateful catalog operations, update policy, and transaction orchestration."""

import domain
import lexer
import search


def op_register(reg, journal, pairs):
    if not lexer.only_keys(pairs, domain.DISH_FIELDS):
        return "BAD_ARG", []
    dish = domain.build_dish(pairs)
    if dish is None:
        return "BAD_ARG", []
    if reg.get(dish.id) is not None:
        return "DUP_ID", []
    journal.record(reg.capture())
    reg.add(dish)
    return "OK", ["OK REGISTER id=%s total=%d" % (dish.id, reg.dish_count())]


def op_update(reg, journal, pairs):
    allowed = {"id", "price", "rating", "prep", "active"}
    if not lexer.only_keys(pairs, allowed) or "id" not in pairs:
        return "BAD_ARG", []
    dish_id = lexer.decode_token(pairs["id"], 1, 16)
    if dish_id is None:
        return "BAD_ARG", []
    fields = [key for key in ("price", "rating", "prep", "active") if key in pairs]
    if not fields:
        return "BAD_ARG", []
    dish = reg.get(dish_id)
    if dish is None:
        return "NOT_FOUND", []
    values = {}
    for key in fields:
        if key == "price":
            value = lexer.decode_int(pairs[key], domain.MIN_PRICE, domain.MAX_PRICE)
        elif key == "rating":
            value = lexer.decode_int(pairs[key], domain.MIN_RATING, domain.MAX_RATING)
        elif key == "prep":
            value = lexer.decode_int(pairs[key], domain.MIN_PREP, domain.MAX_PREP)
        else:
            value = lexer.decode_int(pairs[key], 0, 1)
        if value is None:
            return "BAD_ARG", []
        values[key] = value
    journal.record(reg.capture())
    for key in fields:
        setattr(dish, key, values[key])
    reg.mutations += 1
    return "OK", ["OK UPDATE " + dish.render()]


def op_remove(reg, journal, pairs):
    if not lexer.only_keys(pairs, {"id"}) or "id" not in pairs:
        return "BAD_ARG", []
    dish_id = lexer.decode_token(pairs["id"], 1, 16)
    if dish_id is None:
        return "BAD_ARG", []
    if reg.get(dish_id) is None:
        return "NOT_FOUND", []
    journal.record(reg.capture())
    reg.remove(dish_id)
    return "OK", ["OK REMOVE id=%s total=%d" % (dish_id, reg.dish_count())]


def op_filter(reg, journal, pairs):
    allowed = {"max_price", "min_rating", "cuisine", "diet", "active", "sort", "order", "limit"}
    if not lexer.only_keys(pairs, allowed):
        return "BAD_ARG", []
    max_price = domain.MAX_PRICE
    min_rating = domain.MIN_RATING
    active = 1
    sort_name = "value"
    order = "desc"
    limit = 10
    cuisine = None
    diet = None
    try:
        if "max_price" in pairs:
            max_price = lexer.decode_int(pairs["max_price"], 0, domain.MAX_PRICE)
        if "min_rating" in pairs:
            min_rating = lexer.decode_int(pairs["min_rating"], 0, domain.MAX_RATING)
        if "active" in pairs:
            active = lexer.decode_int(pairs["active"], 0, 1)
        if "limit" in pairs:
            limit = lexer.decode_int(pairs["limit"], 1, 50)
        if "cuisine" in pairs:
            cuisine = lexer.decode_token(pairs["cuisine"], 1, 20)
        if "diet" in pairs:
            diet = lexer.decode_token(pairs["diet"], 1, 20)
        if "sort" in pairs:
            sort_name = lexer.decode_token(pairs["sort"], 1, 12)
        if "order" in pairs:
            order = lexer.decode_token(pairs["order"], 1, 12)
    except (KeyError, TypeError):
        return "BAD_ARG", []
    if None in (max_price, min_rating, active, limit, sort_name, order):
        return "BAD_ARG", []
    if cuisine is not None and cuisine is None:
        return "BAD_ARG", []
    if cuisine is None and "cuisine" in pairs:
        return "BAD_ARG", []
    if diet is None and "diet" in pairs:
        return "BAD_ARG", []
    if sort_name not in ("value", "rating", "price", "prep", "id"):
        return "BAD_ARG", []
    if order not in ("asc", "desc"):
        return "BAD_ARG", []
    rows = search.filter_dishes(reg, max_price, min_rating, cuisine, diet, active,
                                sort_name, order)
    if not rows:
        return "OK", ["EMPTY FILTER matched=0"]
    shown = rows[:limit]
    lines = [dish.render(index + 1) for index, dish in enumerate(shown)]
    lines.append("END FILTER matched=%d shown=%d" % (len(rows), len(shown)))
    return "OK", lines


def op_plan(reg, journal, pairs):
    allowed = {"user", "budget", "count", "cuisine", "diet", "mode"}
    if not lexer.only_keys(pairs, allowed):
        return "BAD_ARG", []
    if not lexer.require_keys(pairs, ("user", "budget", "count")):
        return "BAD_ARG", []
    user = lexer.decode_token(pairs["user"], 1, 16)
    budget = lexer.decode_int(pairs["budget"], 0, 1000000)
    count = lexer.decode_int(pairs["count"], 1, domain.MAX_COUNT)
    cuisine = None
    diet = None
    mode = "pickup"
    if "cuisine" in pairs:
        cuisine = lexer.decode_token(pairs["cuisine"], 1, 20)
    if "diet" in pairs:
        diet = lexer.decode_token(pairs["diet"], 1, 20)
    if "mode" in pairs:
        mode = lexer.decode_token(pairs["mode"], 1, 12)
    if None in (user, budget, count, mode):
        return "BAD_ARG", []
    if cuisine is None and "cuisine" in pairs:
        return "BAD_ARG", []
    if diet is None and "diet" in pairs:
        return "BAD_ARG", []
    if mode not in ("pickup", "delivery"):
        return "BAD_ARG", []
    fee = domain.DELIVERY_FEE if mode == "delivery" else 0
    if budget < fee:
        return "BUDGET", []
    chosen, spend, value = search.select_plan(reg, budget, count, cuisine, diet, fee)
    if not chosen:
        return "NO_MATCH", []
    plan = domain.Plan(user, [dish.id for dish in chosen], spend, fee, mode, value)
    journal.record(reg.capture())
    reg.set_plan(plan)
    items = ",".join(plan.items)
    return "OK", ["OK PLAN user=%s items=%s count=%d spend=%d fee=%d total=%d value=%d" % (
        user, items, len(plan.items), spend, fee, plan.total, value)]


def op_rollback(reg, journal, pairs):
    if not lexer.only_keys(pairs, {"steps"}):
        return "BAD_ARG", []
    steps = 1
    if "steps" in pairs:
        steps = lexer.decode_int(pairs["steps"], 1, 50)
    if steps is None:
        return "BAD_ARG", []
    actual = journal.rollback(reg, steps)
    if actual == 0:
        return "EMPTY_JOURNAL", []
    return "OK", ["OK ROLLBACK rolled=%d remaining=%d dishes=%d plans=%d" % (
        actual, journal.size(), reg.dish_count(), reg.plan_count())]


def op_report(reg, journal, pairs, metrics):
    if pairs:
        return "BAD_ARG", []
    return "OK", metrics.report_lines(reg, journal)
