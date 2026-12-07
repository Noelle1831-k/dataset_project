"use strict";

const domain = require("./domain");

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function matches(dish, maxPrice, minRating, cuisine, diet, active) {
  if (dish.price > maxPrice || dish.rating < minRating || dish.active !== active) return false;
  if (cuisine !== null && dish.cuisine !== cuisine) return false;
  if (diet !== null && dish.diet !== diet) return false;
  return true;
}

function filterDishes(reg, maxPrice, minRating, cuisine, diet, active, sortName, order) {
  const rows = reg.orderedDishes().filter((dish) =>
    matches(dish, maxPrice, minRating, cuisine, diet, active));
  if (sortName === "id") {
    rows.sort((left, right) => order === "desc" ? compareIds(right, left) : compareIds(left, right));
    return rows;
  }
  rows.sort(compareIds);
  rows.sort((left, right) => {
    let primary = 0;
    if (sortName === "rating") primary = left.rating - right.rating;
    else if (sortName === "price") primary = left.price - right.price;
    else if (sortName === "prep") primary = left.prep - right.prep;
    else primary = domain.valueOfDish(left) - domain.valueOfDish(right);
    if (primary !== 0) return order === "desc" ? -primary : primary;
    return compareIds(left, right);
  });
  return rows;
}

function compareCandidates(left, right) {
  const valuePart = domain.valueOfDish(right) - domain.valueOfDish(left);
  if (valuePart !== 0) return valuePart;
  if (left.rating !== right.rating) return right.rating - left.rating;
  if (left.price !== right.price) return left.price - right.price;
  if (left.prep !== right.prep) return left.prep - right.prep;
  return compareIds(left, right);
}

function selectPlan(reg, budget, count, cuisine, diet, fee) {
  let remaining = budget - fee;
  const candidates = reg.orderedDishes().filter((dish) =>
    dish.active === 1 && (cuisine === null || dish.cuisine === cuisine)
    && (diet === null || dish.diet === diet));
  const chosen = [];
  const chosenIds = new Set();
  let spend = 0;
  let value = 0;
  for (let index = 0; index < count; index += 1) {
    const affordable = candidates.filter((dish) =>
      dish.price <= remaining && !chosenIds.has(dish.id));
    if (affordable.length === 0) break;
    affordable.sort(compareCandidates);
    const best = affordable[0];
    chosen.push(best);
    chosenIds.add(best.id);
    remaining -= best.price;
    spend += best.price;
    value += domain.valueOfDish(best);
  }
  return { chosen, spend, value };
}

module.exports = { compareIds, matches, filterDishes, selectPlan };
