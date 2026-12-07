"use strict";

const domain = require("./domain");

function compareRank(left, right) {
  const leftUtil = domain.utilBps(left);
  const rightUtil = domain.utilBps(right);
  if (leftUtil !== rightUtil) {
    return rightUtil - leftUtil;
  }
  if (left.ident < right.ident) {
    return -1;
  }
  if (left.ident > right.ident) {
    return 1;
  }
  return 0;
}

function filterEnvelopes(envelopes, mode, minBps, maxBps) {
  const picked = envelopes.filter((env) => {
    if (!domain.matchesMode(env, mode)) {
      return false;
    }
    const util = domain.utilBps(env);
    return util >= minBps && util <= maxBps;
  });
  return picked.sort(compareRank);
}

function topK(envelopes, k) {
  if (k <= 0) {
    return [];
  }
  return envelopes.slice().sort(compareRank).slice(0, k);
}

function countOver(envelopes) {
  let total = 0;
  envelopes.forEach((env) => {
    if (env.spent > env.limit) {
      total += 1;
    }
  });
  return total;
}

module.exports = { compareRank, filterEnvelopes, topK, countOver };
