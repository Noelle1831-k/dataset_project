"use strict";

function topRestaurant(store) {
  let best = null;
  let bestRevenue = -1;
  for (const house of store.restaurants) {
    let total = 0;
    for (const record of store.orders) {
      if (record.rid === house.rid) {
        total += record.total;
      }
    }
    if (total <= 0) {
      continue;
    }
    if (total > bestRevenue || (total === bestRevenue && house.rid < best.rid)) {
      best = house;
      bestRevenue = total;
    }
  }
  if (best === null) {
    return "-";
  }
  return best.rid;
}

function topDish(store) {
  let best = null;
  let bestQty = 0;
  for (const dish of store.dishes) {
    let units = 0;
    for (const record of store.orders) {
      if (record.did === dish.did) {
        units += record.qty;
      }
    }
    if (units <= 0) {
      continue;
    }
    if (units > bestQty || (units === bestQty && dish.did < best.did)) {
      best = dish;
      bestQty = units;
    }
  }
  if (best === null) {
    return "-";
  }
  return best.did;
}

function statsLines(store, journal) {
  const revenue = store.totals();
  const active = store.orders.length;
  let average = 0;
  if (active > 0) {
    average = Math.floor(revenue / active);
  }
  const line = "STATS orders=" + store.ordersPlaced +
    " active=" + active +
    " revenue=" + revenue +
    " avg=" + average +
    " top_restaurant=" + topRestaurant(store) +
    " top_dish=" + topDish(store) +
    " actions=" + journal.size();
  return { lines: [line, "END 1"], count: 1 };
}

module.exports = { topRestaurant, topDish, statsLines };
