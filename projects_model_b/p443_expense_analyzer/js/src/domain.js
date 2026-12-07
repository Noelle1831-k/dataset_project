"use strict";

const STATUS = Object.freeze({
  UNDER: "UNDER",
  EXACT: "EXACT",
  OVER: "OVER",
  UNBUDGETED: "UNBUDGETED",
});

function buildExpense(ident, category, amount) {
  if (ident.length === 0 || category.length === 0 || amount < 0) {
    throw new Error("invalid expense");
  }
  return { ident, category, amount };
}

function buildBudget(category, limit) {
  if (category.length === 0 || limit < 0) {
    throw new Error("invalid budget");
  }
  return { category, limit };
}

function classify(spend, limit) {
  if (limit < 0) {
    return STATUS.UNBUDGETED;
  }
  if (spend < limit) {
    return STATUS.UNDER;
  }
  if (spend === limit) {
    return STATUS.EXACT;
  }
  return STATUS.OVER;
}

function projectRow(category, spend, limit) {
  const status = classify(spend, limit);
  const remaining = limit < 0 ? 0 : limit - spend;
  return { category, spend, limit, remaining, status };
}

function overrun(spend, limit) {
  if (limit >= 0 && spend > limit) {
    return spend - limit;
  }
  return 0;
}

module.exports = { STATUS, buildExpense, buildBudget, classify, projectRow, overrun };
