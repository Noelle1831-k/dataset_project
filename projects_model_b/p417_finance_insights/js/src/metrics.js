// Integer statistics and fixed report formatting.
function truncDiv(numerator, denominator) {
  if (denominator === 0) return 0;
  const sign = numerator < 0 ? -1 : 1;
  return sign * Math.floor(Math.abs(numerator) / Math.abs(denominator));
}

function medianAmount(transactions) {
  const values = transactions.map((txn) => txn.amount).sort((a, b) => a - b);
  const count = values.length;
  if (count === 0) return 0;
  if (count % 2 === 1) return values[Math.floor(count / 2)];
  return Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
}

function topCategory(transactions) {
  const totals = {};
  for (const txn of transactions) {
    totals[txn.category] = (totals[txn.category] || 0) + txn.amount;
  }
  const names = Object.keys(totals);
  if (names.length === 0) return "-";
  names.sort((a, b) => (totals[b] - totals[a]) || (a < b ? -1 : a > b ? 1 : 0));
  return names[0];
}

function savingsBps(account) {
  if (account.income === 0) return 0;
  return truncDiv(account.net * 10000, account.income);
}

function renderAccountReport(account, transactions) {
  return `OK REPORT ${account.accountId} ${account.income} ${account.expense} ` +
    `${account.net} ${transactions.length} ${medianAmount(transactions)} ` +
    `${savingsBps(account)} ${topCategory(transactions)}`;
}

function renderRankings(accounts) {
  const lines = [`OK TOP ${accounts.length}`];
  accounts.forEach((item, index) => {
    lines.push(`RANK ${index + 1} ${item.accountId} ${item.net} ${item.income} ${item.expense}`);
  });
  return lines;
}

module.exports = {
  truncDiv, medianAmount, topCategory, savingsBps, renderAccountReport, renderRankings,
};
