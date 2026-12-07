"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");

function createOperations(reg, log) {
  function register(pairs) {
    if (!lexer.onlyKeys(pairs, domain.DISH_FIELDS)) return { status: "BAD_ARG", lines: [] };
    const dish = domain.buildDish(pairs);
    if (dish === null) return { status: "BAD_ARG", lines: [] };
    if (reg.get(dish.id) !== null) return { status: "DUP_ID", lines: [] };
    log.record(reg.capture());
    reg.add(dish);
    return { status: "OK", lines: [`OK REGISTER id=${dish.id} total=${reg.dishCount()}`] };
  }

  function update(pairs) {
    const allowed = ["id", "price", "rating", "prep", "active"];
    if (!lexer.onlyKeys(pairs, allowed) || !Object.prototype.hasOwnProperty.call(pairs, "id")) {
      return { status: "BAD_ARG", lines: [] };
    }
    const dishId = lexer.decodeToken(pairs.id, 1, 16);
    if (dishId === null) return { status: "BAD_ARG", lines: [] };
    const fields = ["price", "rating", "prep", "active"].filter((key) =>
      Object.prototype.hasOwnProperty.call(pairs, key));
    if (fields.length === 0) return { status: "BAD_ARG", lines: [] };
    const dish = reg.get(dishId);
    if (dish === null) return { status: "NOT_FOUND", lines: [] };
    const values = {};
    for (let index = 0; index < fields.length; index += 1) {
      const key = fields[index];
      let value = null;
      if (key === "price") value = lexer.decodeInt(pairs[key], domain.MIN_PRICE, domain.MAX_PRICE);
      else if (key === "rating") value = lexer.decodeInt(pairs[key], domain.MIN_RATING, domain.MAX_RATING);
      else if (key === "prep") value = lexer.decodeInt(pairs[key], domain.MIN_PREP, domain.MAX_PREP);
      else value = lexer.decodeInt(pairs[key], 0, 1);
      if (value === null) return { status: "BAD_ARG", lines: [] };
      values[key] = value;
    }
    log.record(reg.capture());
    fields.forEach((key) => { dish[key] = values[key]; });
    reg.noteMutation();
    return { status: "OK", lines: [`OK UPDATE ${domain.renderDish(dish)}`] };
  }

  function remove(pairs) {
    if (!lexer.onlyKeys(pairs, ["id"]) || !Object.prototype.hasOwnProperty.call(pairs, "id")) {
      return { status: "BAD_ARG", lines: [] };
    }
    const dishId = lexer.decodeToken(pairs.id, 1, 16);
    if (dishId === null) return { status: "BAD_ARG", lines: [] };
    if (reg.get(dishId) === null) return { status: "NOT_FOUND", lines: [] };
    log.record(reg.capture());
    reg.remove(dishId);
    return { status: "OK", lines: [`OK REMOVE id=${dishId} total=${reg.dishCount()}`] };
  }

  function filter(pairs) {
    const allowed = ["max_price", "min_rating", "cuisine", "diet", "active", "sort", "order", "limit"];
    if (!lexer.onlyKeys(pairs, allowed)) return { status: "BAD_ARG", lines: [] };
    let maxPrice = domain.MAX_PRICE;
    let minRating = domain.MIN_RATING;
    let active = 1;
    let sortName = "value";
    let order = "desc";
    let limit = 10;
    let cuisine = null;
    let diet = null;
    if ("max_price" in pairs) maxPrice = lexer.decodeInt(pairs.max_price, 0, domain.MAX_PRICE);
    if ("min_rating" in pairs) minRating = lexer.decodeInt(pairs.min_rating, 0, domain.MAX_RATING);
    if ("active" in pairs) active = lexer.decodeInt(pairs.active, 0, 1);
    if ("limit" in pairs) limit = lexer.decodeInt(pairs.limit, 1, 50);
    if ("cuisine" in pairs) cuisine = lexer.decodeToken(pairs.cuisine, 1, 20);
    if ("diet" in pairs) diet = lexer.decodeToken(pairs.diet, 1, 20);
    if ("sort" in pairs) sortName = lexer.decodeToken(pairs.sort, 1, 12);
    if ("order" in pairs) order = lexer.decodeToken(pairs.order, 1, 12);
    if ([maxPrice, minRating, active, limit, sortName, order].some((item) => item === null)) {
      return { status: "BAD_ARG", lines: [] };
    }
    if (cuisine === null && "cuisine" in pairs) return { status: "BAD_ARG", lines: [] };
    if (diet === null && "diet" in pairs) return { status: "BAD_ARG", lines: [] };
    if (!["value", "rating", "price", "prep", "id"].includes(sortName)) {
      return { status: "BAD_ARG", lines: [] };
    }
    if (!["asc", "desc"].includes(order)) return { status: "BAD_ARG", lines: [] };
    const rows = search.filterDishes(reg, maxPrice, minRating, cuisine, diet, active,
      sortName, order);
    if (rows.length === 0) return { status: "OK", lines: ["EMPTY FILTER matched=0"] };
    const shown = rows.slice(0, limit);
    const lines = [];
    shown.forEach((dish, index) => lines.push(domain.renderDish(dish, index + 1)));
    lines.push(`END FILTER matched=${rows.length} shown=${shown.length}`);
    return { status: "OK", lines };
  }

  function plan(pairs) {
    const allowed = ["user", "budget", "count", "cuisine", "diet", "mode"];
    if (!lexer.onlyKeys(pairs, allowed)
      || !lexer.requireKeys(pairs, ["user", "budget", "count"])) {
      return { status: "BAD_ARG", lines: [] };
    }
    const user = lexer.decodeToken(pairs.user, 1, 16);
    const budget = lexer.decodeInt(pairs.budget, 0, 1000000);
    const count = lexer.decodeInt(pairs.count, 1, domain.MAX_COUNT);
    let cuisine = null;
    let diet = null;
    let mode = "pickup";
    if ("cuisine" in pairs) cuisine = lexer.decodeToken(pairs.cuisine, 1, 20);
    if ("diet" in pairs) diet = lexer.decodeToken(pairs.diet, 1, 20);
    if ("mode" in pairs) mode = lexer.decodeToken(pairs.mode, 1, 12);
    if ([user, budget, count, mode].some((item) => item === null)) {
      return { status: "BAD_ARG", lines: [] };
    }
    if (cuisine === null && "cuisine" in pairs) return { status: "BAD_ARG", lines: [] };
    if (diet === null && "diet" in pairs) return { status: "BAD_ARG", lines: [] };
    if (!["pickup", "delivery"].includes(mode)) return { status: "BAD_ARG", lines: [] };
    const fee = mode === "delivery" ? domain.DELIVERY_FEE : 0;
    if (budget < fee) return { status: "BUDGET", lines: [] };
    const selection = search.selectPlan(reg, budget, count, cuisine, diet, fee);
    if (selection.chosen.length === 0) return { status: "NO_MATCH", lines: [] };
    const ids = selection.chosen.map((dish) => dish.id);
    const planRecord = domain.makePlan(user, ids, selection.spend, fee, mode, selection.value);
    log.record(reg.capture());
    reg.setPlan(planRecord);
    return {
      status: "OK",
      lines: [`OK PLAN user=${user} items=${ids.join(",")} count=${ids.length} ` +
        `spend=${selection.spend} fee=${fee} total=${selection.spend + fee} value=${selection.value}`],
    };
  }

  function rollback(pairs) {
    if (!lexer.onlyKeys(pairs, ["steps"])) return { status: "BAD_ARG", lines: [] };
    let steps = 1;
    if ("steps" in pairs) steps = lexer.decodeInt(pairs.steps, 1, 50);
    if (steps === null) return { status: "BAD_ARG", lines: [] };
    const actual = log.rollback(reg, steps);
    if (actual === 0) return { status: "EMPTY_JOURNAL", lines: [] };
    return {
      status: "OK",
      lines: [`OK ROLLBACK rolled=${actual} remaining=${log.size()} ` +
        `dishes=${reg.dishCount()} plans=${reg.planCount()}`],
    };
  }

  function report(pairs) {
    if (Object.keys(pairs).length > 0) return { status: "BAD_ARG", lines: [] };
    return { status: "OK", lines: metrics.reportLines(reg, log) };
  }

  return { register, update, remove, filter, plan, rollback, report };
}

module.exports = { createOperations };
