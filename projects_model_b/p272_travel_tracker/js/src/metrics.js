"use strict";

const { tripStatus } = require("./domain");

function renderRow(trip) {
  return ("ROW id=" + trip.id + " dest=" + trip.dest + " year=" + trip.year +
    " status=" + tripStatus(trip) + " days=" + trip.days + " cost=" + trip.cost +
    " rating=" + trip.rating + " activity=" + trip.activity + " photos=" + trip.photos);
}

function renderRank(rank, trip, metric) {
  return "RANK rank=" + rank + " id=" + trip.id + " " + metric + "=" + trip[metric];
}

function computeReport(trips, fields) {
  for (const key of Object.keys(fields)) {
    if (key !== "scope") return { line: null, error: "BAD_ARG" };
  }
  const scope = fields.scope === undefined ? "all" : fields.scope;
  if (scope !== "all" && scope !== "past" && scope !== "future") {
    return { line: null, error: "BAD_ARG" };
  }
  const selected = trips.filter((trip) => scope === "all" || tripStatus(trip) === scope);
  const ratings = selected.map((trip) => trip.rating).sort((a, b) => a - b);
  const count = selected.length;
  let totalDays = 0;
  let totalCost = 0;
  for (const trip of selected) {
    totalDays += trip.days;
    totalCost += trip.cost;
  }
  let totalRating = 0;
  for (const rating of ratings) totalRating += rating;
  const avgRating = count ? Math.floor(totalRating / count) : 0;
  const medianRating = count ? ratings[Math.floor((count - 1) / 2)] : 0;
  const p90Index = count ? Math.floor((9 * count + 9) / 10) - 1 : 0;
  const p90Rating = count ? ratings[p90Index] : 0;
  let outliers = 0;
  for (const rating of ratings) {
    if (rating >= 9000) outliers += 1;
  }
  const line = ("REPORT scope=" + scope + " count=" + count + " total_days=" + totalDays +
    " total_cost=" + totalCost + " avg_rating=" + avgRating + " median_rating=" + medianRating +
    " p90_rating=" + p90Rating + " outliers=" + outliers);
  return { line, error: "" };
}

module.exports = { renderRow, renderRank, computeReport };
