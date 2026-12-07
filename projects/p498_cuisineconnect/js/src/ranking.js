// Deterministic multi-key ranking of dishes by revenue and volume.

const { CommandError } = require("./parser");
const { order_subtotal } = require("./store");

function _beats(left, right) {
  if (left[2] !== right[2]) {
    return left[2] > right[2];
  }
  if (left[1] !== right[1]) {
    return left[1] > right[1];
  }
  return left[0] < right[0];
}

function _insert_sorted(rows, row) {
  let pos = rows.length;
  for (let i = 0; i < rows.length; i += 1) {
    if (_beats(row, rows[i])) {
      pos = i;
      break;
    }
  }
  rows.splice(pos, 0, row);
  return rows;
}

function _line_share(store, order) {
  const total = order_subtotal(store, order);
  let gross = 0;
  for (const line of order.lines) {
    gross += store.dishes[line[0]].price * line[1];
  }
  const pairs = [];
  if (gross <= 0) {
    return pairs;
  }
  for (const line of order.lines) {
    const part = Math.floor((total * store.dishes[line[0]].price * line[1]) / gross);
    pairs.push([line[0], part]);
  }
  return pairs;
}

function build_rank_table(store, rid) {
  const units = store.dish_revenue(rid)[0];
  const net = {};
  for (const key of Object.keys(units).map(Number).sort((a, b) => a - b)) {
    net[key] = 0;
  }
  for (const order of store.sorted_orders()) {
    if (order.rid !== rid || order.status === "CANCELED") {
      continue;
    }
    const share = _line_share(store, order);
    for (const entry of share) {
      net[entry[0]] += entry[1];
    }
  }
  const rows = [];
  const ids = Object.keys(units).map(Number).sort((a, b) => a - b);
  for (const dishId of ids) {
    _insert_sorted(rows, [dishId, units[dishId], net[dishId]]);
  }
  return rows;
}

function rank_report(store, rid, k) {
  if (!(rid in store.restaurants)) {
    throw new CommandError("NOTFOUND");
  }
  if (k < 1) {
    throw new CommandError("ARG");
  }
  const rows = build_rank_table(store, rid);
  let limit = k;
  if (limit > rows.length) {
    limit = rows.length;
  }
  const lines = ["OK RANK " + rid + " " + limit];
  for (let pos = 0; pos < limit; pos += 1) {
    const row = rows[pos];
    const dish = store.dishes[row[0]];
    lines.push("RANK " + (pos + 1) + " " + row[0] + " " + dish.name + " " +
      row[1] + " " + row[2]);
  }
  return lines;
}

module.exports = { build_rank_table, rank_report };
