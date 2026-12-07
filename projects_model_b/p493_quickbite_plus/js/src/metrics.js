"use strict";

const domain = require("./domain");
const registry = require("./registry");

function meanPrice(dishes) {
  if (dishes.length === 0) return 0;
  const total = dishes.reduce((running, dish) => running + dish.price, 0);
  return Math.floor(total / dishes.length);
}

function medianPrice(dishes) {
  if (dishes.length === 0) return 0;
  const ordered = dishes.map((dish) => dish.price).sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function p90Rating(dishes) {
  if (dishes.length === 0) return 0;
  const ordered = dishes.map((dish) => dish.rating).sort((left, right) => left - right);
  const index = Math.floor((9 * ordered.length + 9) / 10) - 1;
  return ordered[index];
}

function topCuisine(dishes) {
  const counts = registry.cuisineCounts(dishes);
  const names = Object.keys(counts).sort();
  let best = "-";
  let bestCount = -1;
  names.forEach((name) => {
    if (counts[name] > bestCount) {
      best = name;
      bestCount = counts[name];
    }
  });
  return best;
}

function topValueDish(dishes) {
  if (dishes.length === 0) return "-";
  const ordered = dishes.slice().sort((left, right) => {
    const valuePart = domain.valueOfDish(right) - domain.valueOfDish(left);
    if (valuePart !== 0) return valuePart;
    return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
  });
  return ordered[0].id;
}

function reportLines(reg, log) {
  const dishes = reg.orderedDishes();
  const active = dishes.filter((dish) => dish.active === 1).length;
  const premium = dishes.filter(domain.isPremium).length;
  const line = `REPORT dishes=${dishes.length} active=${active} plans=${reg.planCount()} ` +
    `premium=${premium} avg_price=${meanPrice(dishes)} median_price=${medianPrice(dishes)} ` +
    `p90_rating=${p90Rating(dishes)} top_cuisine=${topCuisine(dishes)} ` +
    `top_value=${topValueDish(dishes)} mutations=${reg.mutationCount()} ` +
    `rollbacks=${log.rollbacks()} commands=${reg.commandCount()}`;
  return [line];
}

module.exports = { meanPrice, medianPrice, p90Rating, topCuisine, topValueDish, reportLines };
