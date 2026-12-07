const { scan } = require("./query");
const { compareText } = require("./ranking");

function summaryLine(store, low, high) {
  const entries = scan(store, low, high, null);
  let income = 0;
  let expense = 0;
  const expenseValues = [];
  const categoryTotals = {};
  for (const entry of entries) {
    if (entry.kind === "INCOME") {
      income += entry.amount;
    } else {
      expense += entry.amount;
      expenseValues.push(entry.amount);
      categoryTotals[entry.category] = (categoryTotals[entry.category] || 0) + entry.amount;
    }
  }
  const net = income - expense;
  const expenseCount = expenseValues.length;
  const average = expenseCount > 0 ? Math.floor(expense / expenseCount) : 0;
  let median = 0;
  if (expenseCount > 0) {
    expenseValues.sort((left, right) => left - right);
    const middle = Math.floor(expenseCount / 2);
    if (expenseCount % 2 === 1) {
      median = expenseValues[middle];
    } else {
      median = Math.floor((expenseValues[middle - 1] + expenseValues[middle]) / 2);
    }
  }
  let topCategory = "NONE";
  if (Object.keys(categoryTotals).length > 0) {
    const names = Object.keys(categoryTotals);
    names.sort((left, right) => {
      if (categoryTotals[left] !== categoryTotals[right]) {
        return categoryTotals[right] - categoryTotals[left];
      }
      return compareText(left, right);
    });
    topCategory = names[0];
  }
  return `SUMMARY income=${income} expense=${expense} net=${net} count=${entries.length} ` +
    `avg_expense=${average} median_expense=${median} top_category=${topCategory}`;
}

module.exports = { summaryLine };
