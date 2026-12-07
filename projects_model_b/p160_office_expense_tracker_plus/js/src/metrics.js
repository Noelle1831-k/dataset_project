// Integer statistics and canonical report text rendering.
"use strict";

const { UNSET_BUDGET, budgetLabel } = require("./domain");
const { categoryRows } = require("./search");

function expenseStats(items) {
  const values = items.map((item) => item.amountCents).sort((left, right) => left - right);
  const count = values.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0 };
  }
  const total = values.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / count);
  const median = values[Math.floor(count / 2)];
  const rank = Math.floor((90 * count + 99) / 100);
  return { count, total, mean, median, p90: values[rank - 1] };
}

function renderFilter(items) {
  const total = items.reduce((sum, item) => sum + item.amountCents, 0);
  const lines = [`FILTER count=${items.length} total_cents=${total}`];
  for (const item of items) {
    lines.push(`EXPENSE id=${item.expenseId} category=${item.category} amount_cents=${item.amountCents}`);
  }
  return lines;
}

function renderStats(scope, items, limitCents) {
  const stats = expenseStats(items);
  const over = scope !== "*" && limitCents !== UNSET_BUDGET && stats.total > limitCents ? 1 : 0;
  return `STATS category=${scope} count=${stats.count} total_cents=${stats.total} mean_cents=${stats.mean} median_cents=${stats.median} p90_cents=${stats.p90} over_budget=${over}`;
}

function renderTop(rows) {
  const lines = [`TOP k=${rows.length}`];
  for (let index = 0; index < rows.length; index += 1) {
    const [name, total, count] = rows[index];
    lines.push(`RANK ${index + 1} category=${name} total_cents=${total} count=${count}`);
  }
  return lines;
}

function renderCategories(registry) {
  const rows = categoryRows(registry);
  const lines = [`CATEGORIES count=${rows.length}`];
  for (const [name, spend, budget, over] of rows) {
    lines.push(`CATEGORY name=${name} spend_cents=${spend} budget_cents=${budgetLabel(budget)} over_budget=${over}`);
  }
  return lines;
}

module.exports = { expenseStats, renderFilter, renderStats, renderTop, renderCategories };
