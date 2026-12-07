"use strict";

const { ACTIVITIES } = require("./domain");
const { decodeInt } = require("./lexer");

const SORT_KEYS = ["id", "dest", "year", "days", "cost", "rating", "photos", "activity"];
const LEADER_KEYS = ["rating", "cost", "days", "photos"];
const FILTER_KEYS = new Set(["activity", "status", "year", "min_rating", "max_rating",
  "min_days", "max_days", "max_cost", "sort", "order", "top"]);

function compareTrips(left, right, key, descending) {
  const lv = left[key];
  const rv = right[key];
  if (lv !== rv) {
    if (descending) return lv > rv ? -1 : 1;
    return lv < rv ? -1 : 1;
  }
  if (left.id === right.id) return 0;
  return left.id < right.id ? -1 : 1;
}

function orderTrips(trips, key, order) {
  const descending = order === "desc";
  return trips.slice().sort((a, b) => compareTrips(a, b, key, descending));
}

function filterTrips(trips, fields) {
  for (const key of Object.keys(fields)) {
    if (!FILTER_KEYS.has(key)) return { rows: null, error: "BAD_ARG" };
  }
  const activity = fields.activity;
  if (activity !== undefined && !ACTIVITIES.includes(activity)) {
    return { rows: null, error: "BAD_ARG" };
  }
  const status = fields.status;
  if (status !== undefined && status !== "past" && status !== "future") {
    return { rows: null, error: "BAD_ARG" };
  }
  const specs = [["year", 1900, 2100], ["min_rating", 0, 10000], ["max_rating", 0, 10000],
    ["min_days", 1, 365], ["max_days", 1, 365], ["max_cost", 0, 100000000], ["top", 1, 100]];
  const limits = {};
  for (const spec of specs) {
    if (fields[spec[0]] === undefined) continue;
    const decoded = decodeInt(fields[spec[0]], spec[1], spec[2]);
    if (decoded.error) return { rows: null, error: decoded.error };
    limits[spec[0]] = decoded.value;
  }
  const sortKey = fields.sort === undefined ? "id" : fields.sort;
  if (!SORT_KEYS.includes(sortKey)) return { rows: null, error: "BAD_ARG" };
  const order = fields.order === undefined ? "asc" : fields.order;
  if (order !== "asc" && order !== "desc") return { rows: null, error: "BAD_ARG" };
  const selected = [];
  for (const trip of trips) {
    if (activity !== undefined && trip.activity !== activity) continue;
    if (status !== undefined && (trip.year < 2026 ? "past" : "future") !== status) continue;
    if (limits.year !== undefined && trip.year !== limits.year) continue;
    if (limits.min_rating !== undefined && trip.rating < limits.min_rating) continue;
    if (limits.max_rating !== undefined && trip.rating > limits.max_rating) continue;
    if (limits.min_days !== undefined && trip.days < limits.min_days) continue;
    if (limits.max_days !== undefined && trip.days > limits.max_days) continue;
    if (limits.max_cost !== undefined && trip.cost > limits.max_cost) continue;
    selected.push(trip);
  }
  let rows = orderTrips(selected, sortKey, order);
  if (limits.top !== undefined) rows = rows.slice(0, limits.top);
  return { rows, error: "" };
}

function leaderboard(trips, fields) {
  for (const key of Object.keys(fields)) {
    if (key !== "key" && key !== "top") return { metric: null, rows: null, error: "BAD_ARG" };
  }
  const metric = fields.key === undefined ? "rating" : fields.key;
  if (!LEADER_KEYS.includes(metric)) return { metric: null, rows: null, error: "BAD_ARG" };
  let top = 10;
  if (fields.top !== undefined) {
    const decoded = decodeInt(fields.top, 1, 100);
    if (decoded.error) return { metric: null, rows: null, error: decoded.error };
    top = decoded.value;
  }
  const rows = orderTrips(trips, metric, "desc").slice(0, top);
  return { metric, rows, error: "" };
}

module.exports = { filterTrips, leaderboard };
