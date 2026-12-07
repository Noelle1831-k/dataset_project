// Integer-cent rollups and canonical report rendering.
const { KIND_EXPENSE, KIND_INCOME, savingsCredit, classifyStatus } = require("./domain");

function summarize(plan) {
  let income = plan.income;
  let expenses = 0;
  const categories = new Map();
  for (const entry of plan.records) {
    if (entry.kind === KIND_INCOME) {
      income += entry.amount;
    } else if (entry.kind === KIND_EXPENSE) {
      expenses += entry.amount;
      categories.set(entry.category, (categories.get(entry.category) || 0) + entry.amount);
    }
  }
  const remaining = income - expenses;
  const credit = savingsCredit(remaining, plan.goal);
  const progress = plan.goal === 0 ? 10000 : Math.floor((credit * 10000) / plan.goal);
  const utilization = income > 0 ? Math.floor((expenses * 10000) / income) : 0;
  const status = classifyStatus(income, expenses, plan.goal, credit);
  return {
    income,
    expenses,
    remaining,
    savings: credit,
    goal: plan.goal,
    progress,
    utilization,
    status,
    categories,
    txns: plan.records.length,
  };
}

function metricValue(plan, metric) {
  const values = summarize(plan);
  if (metric === "expenses") return values.expenses;
  if (metric === "savings") return values.savings;
  if (metric === "utilization") return values.utilization;
  return values.remaining;
}

function reportLines(plan) {
  const values = summarize(plan);
  const lines = [
    `REPORT id=${plan.id} income=${values.income} expenses=${values.expenses} remaining=${values.remaining} ` +
      `savings=${values.savings} goal=${values.goal} progress_bp=${values.progress} ` +
      `utilization_bp=${values.utilization} status=${values.status} txns=${values.txns}`,
  ];
  const counts = new Map();
  for (const entry of plan.records) {
    if (entry.kind === KIND_EXPENSE) {
      counts.set(entry.category, (counts.get(entry.category) || 0) + 1);
    }
  }
  const ordered = Array.from(values.categories.keys()).sort();
  for (const category of ordered) {
    lines.push(
      `CATEGORY id=${plan.id} category=${category} expenses=${values.categories.get(category)} ` +
        `count=${counts.get(category)}`
    );
  }
  return lines;
}

function formatScalar(value) {
  return String(Math.trunc(value));
}

module.exports = { summarize, metricValue, reportLines, formatScalar };
