"use strict";

const query = require("./query");

function paceScore(route) {
  if (route.dur <= 0) {
    return 0;
  }
  return Math.floor((route.dist * 1000) / route.dur);
}

function compareRoutes(left, right) {
  const scoreDiff = paceScore(right) - paceScore(left);
  if (scoreDiff !== 0) {
    return scoreDiff;
  }
  if (left.cost !== right.cost) {
    return left.cost - right.cost;
  }
  return left.rid < right.rid ? -1 : 1;
}

function topK(state, mode, limit) {
  const routes = query.byMode(state, mode);
  routes.sort(compareRoutes);
  if (limit <= 0) {
    return [];
  }
  return routes.slice(0, limit);
}

function formatRanking(picked) {
  if (picked.length === 0) {
    return "OK RANK 0 -";
  }
  const parts = [];
  for (const route of picked) {
    parts.push(route.rid + ":" + String(paceScore(route)));
  }
  return "OK RANK " + String(picked.length) + " " + parts.join(",");
}

function rankCommand(state, mode, limit) {
  return formatRanking(topK(state, mode, limit));
}

module.exports = { paceScore, compareRoutes, topK, formatRanking, rankCommand };
