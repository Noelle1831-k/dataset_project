"use strict";
const parser = require("./parser");

function filter(state, args) {
  if (args.length !== 6) {
    return "ERR SYNTAX";
  }
  const kind = args[0];
  if (kind !== "IN" && kind !== "EX" && kind !== "ALL") {
    return "ERR ARG";
  }
  const category = args[1];
  if (category !== "ALL" && !parser.validCategory(category)) {
    return "ERR ARG";
  }
  const low = parser.parseInteger(args[2], 0, parser.MAX_AMOUNT);
  const high = parser.parseInteger(args[3], 0, parser.MAX_AMOUNT);
  const firstDay = parser.parseInteger(args[4], 1, parser.MAX_DAY);
  const lastDay = parser.parseInteger(args[5], 1, parser.MAX_DAY);
  if (low === null || high === null || firstDay === null || lastDay === null) {
    return "ERR ARG";
  }
  if (low > high || firstDay > lastDay) {
    return "ERR ARG";
  }
  const rows = state.txns.filter((txn) => {
    if (kind !== "ALL" && txn.kind !== kind) {
      return false;
    }
    if (category !== "ALL" && txn.cat !== category) {
      return false;
    }
    if (txn.amount < low || txn.amount > high) {
      return false;
    }
    return txn.day >= firstDay && txn.day <= lastDay;
  });
  rows.sort((left, right) => {
    if (left.day !== right.day) {
      return left.day - right.day;
    }
    if (left.amount !== right.amount) {
      return right.amount - left.amount;
    }
    return left.id - right.id;
  });
  let total = 0;
  const lines = ["RESULT " + rows.length];
  for (const txn of rows) {
    total += txn.kind === "IN" ? txn.amount : -txn.amount;
    lines.push(`TXN ${txn.id} ${txn.kind} ${txn.cat} ${txn.amount} ${txn.day}`);
  }
  lines.push("TOTAL " + total);
  return lines.join("\n");
}

module.exports = { filter };
