"use strict";

function rankedEntries(state) {
  const entries = [];
  for (const dish of state.dishes) {
    if (dish.plates <= 0) {
      continue;
    }
    entries.push({ name: dish.name, net: dish.revenue - dish.cost, plates: dish.plates });
  }
  return entries;
}

function priceList(state) {
  const prices = [];
  for (const dish of state.dishes) {
    prices.push(dish.price);
  }
  prices.sort((left, right) => left - right);
  return prices;
}

function bestByNet(state) {
  let best = null;
  for (const dish of state.dishes) {
    if (dish.plates <= 0) {
      continue;
    }
    const net = dish.revenue - dish.cost;
    if (best === null || net > best[1]) {
      best = [dish.name, net];
    } else if (net === best[1] && dish.name < best[0]) {
      best = [dish.name, net];
    }
  }
  return best;
}

function countActiveStaff(state) {
  let active = 0;
  for (const member of state.staff) {
    if (member.skill > 0) {
      active += 1;
    }
  }
  return active;
}

function menuSize(state) {
  return state.dishes.length;
}

module.exports = { rankedEntries, priceList, bestByNet, countActiveStaff, menuSize };
