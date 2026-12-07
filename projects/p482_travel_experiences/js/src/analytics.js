const { CATEGORIES, SORTED_CATEGORIES } = require("./parser");

function stats(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARGS"];
  }
  const live = store.exps.filter((exp) => exp.active);
  const n = live.length;
  let seats = 0;
  let booked = 0;
  let totalCost = 0;
  let ratingSum = 0;
  for (const exp of live) {
    seats += exp.seats;
    booked += exp.booked;
    totalCost += exp.cost;
    ratingSum += exp.rating;
  }
  const costs = live.map((exp) => exp.cost).sort((a, b) => a - b);
  const median = n > 0 ? costs[Math.floor((n - 1) / 2)] : 0;
  const meanCost = n > 0 ? Math.floor(totalCost / n) : 0;
  const avgRating = n > 0 ? Math.floor(ratingSum / n) : 0;
  const utilBp = seats > 0 ? Math.floor(booked * 10000 / seats) : 0;
  let revenue = 0;
  const catRev = {};
  for (const cat of CATEGORIES) {
    catRev[cat] = 0;
  }
  for (const book of store.books) {
    if (!book.active) {
      continue;
    }
    revenue += book.cost;
    const exp = store.find(book.eid);
    if (exp !== null) {
      catRev[exp.cat] += book.cost;
    }
  }
  let top = "none";
  let best = 0;
  for (const cat of SORTED_CATEGORIES) {
    if (catRev[cat] > best) {
      best = catRev[cat];
      top = cat;
    }
  }
  return ["STATS n=" + n + " seats=" + seats + " booked=" + booked +
    " revenue=" + revenue + " mean_cost=" + meanCost +
    " median_cost=" + median + " util_bp=" + utilBp +
    " avg_rating=" + avgRating + " top=" + top];
}

module.exports = { stats };
