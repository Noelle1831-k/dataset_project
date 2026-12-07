const { DomainError } = require("./domain");
const metrics = require("./metrics");

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function restaurantScores(registry) {
  const scores = new Map();
  for (const user of registry.users.values()) {
    for (const [itemId, qty] of user.selections.entries()) {
      const item = registry.menu.get(itemId);
      if (item === undefined) {
        continue;
      }
      if (!scores.has(item.restaurant)) {
        scores.set(item.restaurant, { qty: 0, revenue: 0 });
      }
      const bucket = scores.get(item.restaurant);
      bucket.qty += qty;
      bucket.revenue += item.price * qty;
    }
  }
  return scores;
}

function rankRestaurants(registry) {
  const entries = Array.from(restaurantScores(registry).entries());
  return entries.sort((left, right) => {
    if (right[1].qty !== left[1].qty) {
      return right[1].qty - left[1].qty;
    }
    if (right[1].revenue !== left[1].revenue) {
      return right[1].revenue - left[1].revenue;
    }
    return compareId(left[0], right[0]);
  });
}

function topK(ranked, k) {
  return ranked.slice(0, k);
}

function filterItems(registry, maxPrice, minPrep) {
  const items = [];
  for (const item of registry.menu.values()) {
    if (item.price <= maxPrice && item.prep >= minPrep) {
      items.push(item);
    }
  }
  return items.sort((left, right) => {
    if (left.price !== right.price) {
      return left.price - right.price;
    }
    return compareId(left.itemId, right.itemId);
  });
}

function leaderboard(registry, k) {
  const rows = topK(rankRestaurants(registry), k);
  if (rows.length === 0) {
    throw new DomainError("EMPTY");
  }
  const catalog = filterItems(registry, 10000, 0);
  return metrics.renderLeaderboard(rows, metrics.menuStats(catalog.map((item) => item.price)));
}

module.exports = { restaurantScores, rankRestaurants, topK, filterItems, leaderboard };
