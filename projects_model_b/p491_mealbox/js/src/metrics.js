const { planCapacity, planBudget } = require("./domain");

function menuStats(prices) {
  const ordered = prices.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return { count: 0, total: 0, average: 0, median: 0 };
  }
  let total = 0;
  for (const price of ordered) {
    total += price;
  }
  const average = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median =
    count % 2 === 1
      ? ordered[middle]
      : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  return { count, total, average, median };
}

function renderRegister(user) {
  return `OK REGISTERED ${user.uid} plan=${user.plan} capacity=${planCapacity(user.plan)} budget=${planBudget(user.plan)} zip=${user.zipcode}`;
}

function renderItem(item) {
  return `OK ITEM ${item.itemId} restaurant=${item.restaurant} price=${item.price} prep=${item.prep} slots=${item.slots}`;
}

function renderBasket(verb, user, itemId, qty, meals, subtotal) {
  return `OK ${verb} ${user.uid} item=${itemId} qty=${qty} meals=${meals}/${planCapacity(user.plan)} subtotal=${subtotal}/${planBudget(user.plan)}`;
}

function renderSchedule(user, fee, subtotal) {
  return `OK SCHEDULE ${user.uid} day=${user.day} window=${user.window} fee=${fee} total=${subtotal + fee} subtotal=${subtotal}`;
}

function renderRollback(user, meals, subtotal) {
  return `OK ROLLBACK ${user.uid} version=${user.version} meals=${meals} subtotal=${subtotal} day=${user.day} window=${user.window}`;
}

function renderLeaderboard(rows, stats) {
  const lines = [];
  for (let index = 0; index < rows.length; index += 1) {
    const restaurant = rows[index][0];
    const score = rows[index][1];
    lines.push(`TOP ${index + 1}|${restaurant}|qty=${score.qty}|revenue=${score.revenue}`);
  }
  let totalQty = 0;
  let totalRevenue = 0;
  for (const row of rows) {
    totalQty += row[1].qty;
    totalRevenue += row[1].revenue;
  }
  lines.push(
    `STATS items=${stats.count} qty=${totalQty} revenue=${totalRevenue} avg_price=${stats.average} median_price=${stats.median}`
  );
  return lines;
}

module.exports = { menuStats, renderRegister, renderItem, renderBasket, renderSchedule, renderRollback, renderLeaderboard };
