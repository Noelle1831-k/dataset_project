"use strict";

function spentByCategory(state) {
  const spends = Object.create(null);
  for (const txn of state.txns) {
    if (txn.kind !== "EX") {
      continue;
    }
    spends[txn.cat] = (spends[txn.cat] || 0) + txn.amount;
  }
  return spends;
}

function topCategories(state, count) {
  const spends = spentByCategory(state);
  const keys = Object.keys(spends);
  keys.sort((left, right) => {
    if (spends[left] !== spends[right]) {
      return spends[right] - spends[left];
    }
    return left < right ? -1 : left > right ? 1 : 0;
  });
  return keys.slice(0, count).map((key) => [key, spends[key]]);
}

function basisPoints(spent, limit) {
  if (limit <= 0) {
    return "-1";
  }
  const numerator = BigInt(spent) * 10000n;
  return (numerator / BigInt(limit)).toString();
}

function budgetStatus(spent, limit) {
  if (limit <= 0) {
    return "NONE";
  }
  if (spent > limit) {
    return "OVER";
  }
  if (BigInt(spent) * 10000n >= BigInt(limit) * 9000n) {
    return "WATCH";
  }
  return "OK";
}

module.exports = { spentByCategory, topCategories, basisPoints, budgetStatus };
