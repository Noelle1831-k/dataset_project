"use strict";
const { topMenu, filterMenu, filterStaff } = require("./search");

function meanValue(values) {
  if (!values.length) return 0;
  let total = 0;
  for (const value of values) total += value;
  return Math.floor(total / values.length);
}

function medianValue(values) {
  if (!values.length) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function renderSummary(game) {
  const prices = game.menu.map((item) => item.price);
  const qualities = game.menu.map((item) => item.quality);
  const profit = game.revenue - game.cost;
  return `REPORT mode=summary tick=${game.tick} budget=${game.budget} reputation=${game.reputation} ` +
    `staff=${game.staff.length} menu=${game.menu.length} served=${game.served} turned=${game.turned} ` +
    `revenue=${game.revenue} cost=${game.cost} profit=${profit} mean_price=${meanValue(prices)} ` +
    `median_price=${medianValue(prices)} mean_quality=${meanValue(qualities)}`;
}

function renderTop(menu, key, limit) {
  const rows = topMenu(menu, key, limit);
  const body = rows.length ? rows.map((row) => `${row[0]}:${row[1]}`).join(",") : "-";
  return `REPORT mode=top key=${key} n=${rows.length} items=${body}`;
}

function renderFilter(game, kind, low, high) {
  let ids;
  if (kind === "menu") ids = filterMenu(game.menu, low, high);
  else if (kind === "staff") ids = filterStaff(game.staff, low, high);
  else throw new Error("BAD_ARG");
  const body = ids.length ? ids.join(",") : "-";
  return `REPORT mode=filter kind=${kind} count=${ids.length} ids=${body}`;
}

module.exports = { meanValue, medianValue, renderSummary, renderTop, renderFilter };
