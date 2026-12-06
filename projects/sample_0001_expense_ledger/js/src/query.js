"use strict";

function listCategoryItems(store, cat) {
  const lines = [];
  for (let i = 0; i < store.expenses.length; i++) {
    const exp = store.expenses[i];
    if (exp.active && exp.category === cat) {
      lines.push(`ITEM ${exp.id} ${exp.cents} ${exp.label}`);
    }
  }
  if (lines.length === 0) {
    return ["EMPTY"];
  }
  return lines;
}

function queryAmountRange(store, lo, hi) {
  let count = 0;
  let total = 0;
  let loSeen = 0;
  let hiSeen = 0;
  for (let i = 0; i < store.expenses.length; i++) {
    const exp = store.expenses[i];
    if (!exp.active) {
      continue;
    }
    if (exp.cents >= lo && exp.cents <= hi) {
      if (count === 0) {
        loSeen = exp.cents;
        hiSeen = exp.cents;
      } else {
        if (exp.cents < loSeen) {
          loSeen = exp.cents;
        }
        if (exp.cents > hiSeen) {
          hiSeen = exp.cents;
        }
      }
      count += 1;
      total += exp.cents;
    }
  }
  return [`RANGE ${count} ${total} ${loSeen} ${hiSeen}`];
}

module.exports = { listCategoryItems, queryAmountRange };
