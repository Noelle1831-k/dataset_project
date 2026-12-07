"use strict";
// Deterministic multi-key ranking: amount descending, id ascending.

function amountKey(exp) {
  return [-exp.amount, exp.eid];
}

function byAmountThenId(items) {
  const copy = items.slice();
  copy.sort((left, right) => {
    if (left.amount !== right.amount) {
      return right.amount - left.amount;
    }
    return left.eid - right.eid;
  });
  return copy;
}

function rankAmounts(values) {
  const copy = values.slice();
  copy.sort((a, b) => a - b);
  return copy;
}

function descendingIndex(items, limit) {
  const ordered = byAmountThenId(items);
  const out = [];
  let index = 0;
  while (index < ordered.length && index < limit) {
    out.push(ordered[index]);
    index += 1;
  }
  return out;
}

function bestOf(items) {
  let chosen = null;
  for (const exp of items) {
    if (chosen === null) {
      chosen = exp;
    } else if (exp.amount > chosen.amount) {
      chosen = exp;
    } else if (exp.amount === chosen.amount && exp.eid < chosen.eid) {
      chosen = exp;
    }
  }
  return chosen;
}

module.exports = { amountKey, byAmountThenId, rankAmounts, descendingIndex, bestOf };
