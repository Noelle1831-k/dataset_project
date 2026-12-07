"use strict";
function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}
function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  return ordered[Math.max(0, rank - 1)];
}
function leaderboard(registry, active, top) {
  const rows = new Map();
  for (const order of active) {
    const dish = registry.dishes[order.did];
    const prior = rows.get(dish.rest) || { revenue: 0, count: 0 };
    rows.set(dish.rest, { revenue: prior.revenue + dish.price * order.qty, count: prior.count + 1 });
  }
  const ranked = Array.from(rows.entries()).sort((left, right) => {
    if (left[1].revenue !== right[1].revenue) return right[1].revenue - left[1].revenue;
    if (left[1].count !== right[1].count) return right[1].count - left[1].count;
    return left[0] < right[0] ? -1 : 1;
  });
  return ranked.slice(0, top).map(([rest, row], index) =>
    `RANK rank=${index + 1} rest=${rest} orders=${row.count} revenue=${row.revenue}`);
}
function evaluateMetrics(registry, top) {
  const active = registry.activeOrders();
  const tickets = [];
  let revenue = 0;
  for (const order of active) {
    const dish = registry.dishes[order.did];
    const value = dish.price * order.qty + (order.mode === "delivery" ? 299 : 0);
    tickets.push(value);
    revenue += value;
  }
  const mean = active.length > 0 ? Math.floor(revenue / active.length) : 0;
  const outliers = active.length > 0 ? tickets.filter((value) => value > mean * 2).length : 0;
  const counts = registry.counts();
  const line = `REPORT dishes=${counts.dishes} orders=${counts.orders} active=${counts.active} cancelled=${counts.cancelled} revenue=${revenue} avg_ticket=${mean} median_ticket=${median(tickets)} p90_ticket=${percentile(tickets, 90)} outliers=${outliers}`;
  return [line, ...leaderboard(registry, active, top)];
}
function renderDish(dish) {
  const tags = dish.tags.length > 0 ? dish.tags.join(",") : "-";
  return `DISH id=${dish.did} rest=${dish.rest} price=${dish.price} prep=${dish.prep} tags=${tags}`;
}
function renderOrder(order, dish, total) {
  return `ORDER id=${order.oid} dish=${order.did} rest=${dish.rest} qty=${order.qty} mode=${order.mode} slot=${order.slot} total=${total} status=${order.status}`;
}
module.exports = { evaluateMetrics, renderDish, renderOrder, median, percentile };
