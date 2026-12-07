// Budget entities, mode constants, builders, and invariant checks.
const KIND_EXPENSE = "expense";
const KIND_INCOME = "income";
const KINDS = [KIND_EXPENSE, KIND_INCOME];
const WARNING_BP = 8000;

function createPlan(planId, income, goal) {
  if (income < 0 || goal < 0) throw new Error("negative plan money");
  return { id: planId, income, goal, records: [] };
}

function createTransaction(kind, category, amount) {
  if (!KINDS.includes(kind) || amount <= 0) throw new Error("transaction invariant");
  return { kind, category, amount };
}

function clonePlan(plan) {
  const records = plan.records.map((entry) => ({
    kind: entry.kind,
    category: entry.category,
    amount: entry.amount,
  }));
  return { id: plan.id, income: plan.income, goal: plan.goal, records };
}

function savingsCredit(remaining, goal) {
  const available = Math.max(remaining, 0);
  return goal > 0 ? Math.min(available, goal) : available;
}

function classifyStatus(income, expenses, goal, credit) {
  if (expenses > income) return "over";
  if (income === 0 && expenses === 0) return "empty";
  if (goal > 0 && credit >= goal) return "goal_met";
  if (income > 0 && Math.floor((expenses * 10000) / income) >= WARNING_BP) return "warning";
  return "ok";
}

module.exports = {
  KIND_EXPENSE,
  KIND_INCOME,
  KINDS,
  WARNING_BP,
  createPlan,
  createTransaction,
  clonePlan,
  savingsCredit,
  classifyStatus,
};
