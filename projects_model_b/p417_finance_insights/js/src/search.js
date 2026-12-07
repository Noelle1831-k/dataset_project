// Predicate scans and deterministic ordering.
const { INCOME } = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function filterTransactions(transactions, kind, low, high) {
  return transactions
    .filter((txn) => (kind === "all" || txn.kind === kind) &&
      low <= txn.amount && txn.amount <= high)
    .sort((a, b) => (b.amount - a.amount) || compareIds(a.txnId, b.txnId));
}

function rankAccounts(accounts, limit) {
  return accounts
    .slice()
    .sort((a, b) => (b.net - a.net) || compareIds(a.accountId, b.accountId))
    .slice(0, limit);
}

function renderFilter(rows) {
  const lines = [`OK FILTER ${rows.length}`];
  for (const txn of rows) {
    lines.push(`TX ${txn.txnId} ${txn.accountId} ${txn.kind} ${txn.amount} ${txn.category} ${txn.delta}`);
  }
  return lines;
}

function incomeTotal(transactions) {
  let total = 0;
  for (const txn of transactions) {
    if (txn.kind === INCOME) total += txn.amount;
  }
  return total;
}

module.exports = { filterTransactions, rankAccounts, renderFilter, incomeTotal };
