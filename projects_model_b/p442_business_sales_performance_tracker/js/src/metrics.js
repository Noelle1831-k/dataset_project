"use strict";
const { CLOSED, OPEN, goalLabel, bpsLabel } = require("./domain");

function collectClosed(sales) {
  return sales.filter((sale) => sale.status === CLOSED);
}

function floorMedian(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function attainment(revenue, goal) {
  if (goal === undefined) return { bps: null, status: "NO_GOAL" };
  const bps = Math.floor((revenue * 10000) / goal);
  return { bps, status: bps >= 10000 ? "ON_TRACK" : "BEHIND" };
}

function reportLine(registry, rep) {
  const sales = registry.forRep(rep);
  const goal = registry.goalFor(rep);
  if (sales.length === 0 && goal === undefined) return "ERR EMPTY";
  const closed = collectClosed(sales);
  let revenue = 0;
  for (const sale of closed) revenue += sale.amount;
  const average = closed.length === 0 ? 0 : Math.floor(revenue / closed.length);
  const median = floorMedian(closed.map((sale) => sale.amount));
  const result = attainment(revenue, goal);
  const goalText = goalLabel(goal);
  const bpsText = bpsLabel(result.bps);
  const opened = sales.filter((sale) => sale.status === OPEN).length;
  return "REPORT rep=" + rep + " deals=" + sales.length + " open=" + opened + " closed=" + closed.length +
    " revenue=" + revenue + " avg=" + average + " median=" + median + " goal=" + goalText +
    " bps=" + bpsText + " status=" + result.status;
}

function boardLine(registry, rank, row) {
  const goal = registry.goalFor(row.rep);
  const result = attainment(row.revenue, goal);
  const goalText = goalLabel(goal);
  const bpsText = bpsLabel(result.bps);
  return "BOARD rank=" + rank + " rep=" + row.rep + " revenue=" + row.revenue +
    " deals=" + row.deals + " goal=" + goalText + " bps=" + bpsText;
}

module.exports = { floorMedian, attainment, reportLine, boardLine };
