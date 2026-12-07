"use strict";

// Aggregate statistics: integer means, medians, totals and report rows.

const { bestWorst } = require("./ranking");

function totalClients(store) {
  return store.clients.length;
}

function totalCapital(store) {
  let total = 0;
  for (const cl of store.clients) {
    if (cl.active) {
      total += cl.capital;
    }
  }
  return total;
}

function meanScore(store) {
  let total = 0;
  let count = 0;
  for (const cl of store.clients) {
    if (!cl.active) {
      continue;
    }
    total += cl.score;
    count += 1;
  }
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianScore(store) {
  const scores = [];
  for (const cl of store.clients) {
    if (cl.active) {
      scores.push(cl.score);
    }
  }
  if (scores.length === 0) {
    return 0;
  }
  scores.sort((a, b) => a - b);
  const mid = Math.floor(scores.length / 2);
  if (scores.length % 2 === 1) {
    return scores[mid];
  }
  return Math.floor((scores[mid - 1] + scores[mid]) / 2);
}

function outlierCount(store) {
  if (store.clients.length === 0) {
    return 0;
  }
  const avg = meanScore(store);
  let hits = 0;
  for (const cl of store.clients) {
    if (!cl.active) {
      continue;
    }
    let delta = cl.score - avg;
    if (delta < 0) {
      delta = -delta;
    }
    if (delta > 250) {
      hits += 1;
    }
  }
  return hits;
}

function growthProjection(client, ticks) {
  let cap = client.capital;
  let n = 0;
  while (n < ticks) {
    const growthBp = (client.alloc[2] + client.alloc[3]) * client.risk;
    cap += Math.floor(cap * growthBp / 1000000);
    n += 1;
  }
  return cap;
}

function statsLine(store) {
  const pair = bestWorst(store);
  const best = pair[0];
  const worst = pair[1];
  const bestTok = best === null ? "-" : String(best);
  const worstTok = worst === null ? "-" : String(worst);
  return "STATS " + totalClients(store) + " " + store.activeCount() +
    " " + meanScore(store) + " " + totalCapital(store) + " " + store.wealth +
    " " + store.tick + " " + bestTok + " " + worstTok;
}

function stateLine(store) {
  return "STATE " + store.tick + " " + store.wealth + " " +
    store.clients.length + " " + store.activeCount() + " " +
    store.capacity + " " + store.history.length;
}

module.exports = {
  totalClients,
  totalCapital,
  meanScore,
  medianScore,
  outlierCount,
  growthProjection,
  statsLine,
  stateLine,
};
