'use strict';

const { BP_SCALE, gapOf } = require('./domain');
const { summarizeGoals } = require('./registry');

function meanFloor(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianFloor(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function formatIncome(txnId, amount, totalIncome, net) {
  return `OK INCOME id=${txnId} amount=${amount} total_income=${totalIncome} net=${net}`;
}

function formatExpense(txnId, amount, totalExpense, net) {
  return `OK EXPENSE id=${txnId} amount=${amount} total_expense=${totalExpense} net=${net}`;
}

function formatGoal(goal) {
  return `OK GOAL id=${goal.goalId} target=${goal.targetCents} due=${goal.dueDay} status=${goal.status()}`;
}

function formatFund(goal, amount) {
  return `OK FUND id=${goal.goalId} amount=${amount} funded=${goal.fundedCents} ` +
    `progress_bp=${goal.progressBp()} status=${goal.status()}`;
}

function formatAlert(goalId, threshold) {
  return `ALERT THRESHOLD id=${goalId} bp=${threshold}`;
}

function formatReport(goal) {
  return `REPORT id=${goal.goalId} target=${goal.targetCents} funded=${goal.fundedCents} ` +
    `gap=${gapOf(goal.fundedCents, goal.targetCents)} progress_bp=${goal.progressBp()} ` +
    `status=${goal.status()} due=${goal.dueDay}`;
}

function formatSummary(registry) {
  const { sumTarget, sumFunded, sumGap, values } = summarizeGoals(registry.goalList());
  let aggregateBp = 0;
  if (sumTarget > 0) {
    aggregateBp = Math.floor((sumFunded * BP_SCALE) / sumTarget);
    if (aggregateBp > BP_SCALE) {
      aggregateBp = BP_SCALE;
    }
  }
  const top = registry.topExpenseCategory();
  return `SUMMARY goals=${registry.goalCount()} target=${sumTarget} funded=${sumFunded} ` +
    `gap=${sumGap} progress_bp=${aggregateBp} mean_bp=${meanFloor(values)} ` +
    `median_bp=${medianFloor(values)} complete=${registry.completeCount()} ` +
    `net=${registry.netCents()} income=${registry.incomeTotal()} ` +
    `expense=${registry.expenseTotal()} top_expense=${top.name} ` +
    `top_expense_amount=${top.amount}`;
}

function formatRollback(steps, restored, goalCount, net) {
  return `ROLLBACK n=${steps} restored=${restored} goals=${goalCount} net=${net}`;
}

function percentOf(bp) {
  return Math.floor(bp / 100);
}

module.exports = { meanFloor, medianFloor, formatIncome, formatExpense, formatGoal,
  formatFund, formatAlert, formatReport, formatSummary, formatRollback, percentOf };
