'use strict';

const { ProtocolError } = require('./lexer');
const { buildGoal, gapOf, scaleBp, statusFor, STATUS_COMPLETE } = require('./domain');

const MAX_GOALS = 128;
const MAX_TXNS = 512;
const MAX_CATEGORIES = 48;
const KIND_INCOME = 'INCOME';
const KIND_EXPENSE = 'EXPENSE';

function cloneGoal(goal) {
  const copy = Object.assign({}, goal);
  copy.fundedCents = goal.fundedCents;
  return copy;
}

function createRegistry() {
  const goals = new Map();
  const order = [];
  const txns = new Map();
  const categories = new Map();
  let incomeCents = 0;
  let expenseCents = 0;
  let nextSeq = 1;

  function findGoal(goalId) {
    const goal = goals.get(goalId);
    if (goal === undefined) {
      throw new ProtocolError('NOT_FOUND');
    }
    return goal;
  }

  function hasGoal(goalId) {
    return goals.has(goalId);
  }

  function hasTxn(txnId) {
    return txns.has(txnId);
  }

  function checkGoalSlot() {
    if (goals.size >= MAX_GOALS) {
      throw new ProtocolError('RANGE');
    }
  }

  function checkTxnSlot() {
    if (txns.size >= MAX_TXNS) {
      throw new ProtocolError('RANGE');
    }
  }

  function checkCategorySlot(category) {
    if (!categories.has(category) && categories.size >= MAX_CATEGORIES) {
      throw new ProtocolError('RANGE');
    }
  }

  function addGoal(goalId, targetCents, dueDay) {
    const goal = buildGoal(goalId, targetCents, dueDay, nextSeq);
    nextSeq += 1;
    goals.set(goalId, goal);
    order.push(goalId);
    return goal;
  }

  function addTxn(txnId, amount, category, kind) {
    txns.set(txnId, { kind, amount, category });
    let slot = categories.get(category);
    if (slot === undefined) {
      slot = { income: 0, expense: 0 };
      categories.set(category, slot);
    }
    if (kind === KIND_INCOME) {
      incomeCents += amount;
      slot.income += amount;
    } else {
      expenseCents += amount;
      slot.expense += amount;
    }
  }

  function netCents() {
    return incomeCents - expenseCents;
  }

  function incomeTotal() {
    return incomeCents;
  }

  function expenseTotal() {
    return expenseCents;
  }

  function goalCount() {
    return goals.size;
  }

  function goalList() {
    const list = [];
    for (const goalId of order) {
      if (goals.has(goalId)) {
        list.push(goals.get(goalId));
      }
    }
    return list;
  }

  function totalIncome() {
    return incomeCents;
  }

  function totalExpense() {
    return expenseCents;
  }

  function completeCount() {
    let count = 0;
    for (const goal of goals.values()) {
      if (statusFor(goal.progressBp()) === STATUS_COMPLETE) {
        count += 1;
      }
    }
    return count;
  }

  function topExpenseCategory() {
    let bestName = 'none';
    let bestAmount = 0;
    for (const [name, slot] of categories.entries()) {
      const amount = slot.expense;
      if (amount > bestAmount || (amount === bestAmount && amount > 0 && name < bestName)) {
        bestName = name;
        bestAmount = amount;
      }
    }
    if (bestAmount === 0) {
      return { name: 'none', amount: 0 };
    }
    return { name: bestName, amount: bestAmount };
  }

  function snapshot() {
    const goalCopy = new Map();
    for (const [goalId, goal] of goals.entries()) {
      goalCopy.set(goalId, cloneGoal(goal));
    }
    const catCopy = new Map();
    for (const [name, slot] of categories.entries()) {
      catCopy.set(name, { income: slot.income, expense: slot.expense });
    }
    const txnCopy = new Map();
    for (const [txnId, txn] of txns.entries()) {
      txnCopy.set(txnId, Object.assign({}, txn));
    }
    return {
      goals: goalCopy,
      order: order.slice(),
      txns: txnCopy,
      categories: catCopy,
      incomeCents,
      expenseCents,
      nextSeq
    };
  }

  function restore(snap) {
    goals.clear();
    for (const [goalId, goal] of snap.goals.entries()) {
      goals.set(goalId, cloneGoal(goal));
    }
    order.length = 0;
    for (const goalId of snap.order) {
      order.push(goalId);
    }
    txns.clear();
    for (const [txnId, txn] of snap.txns.entries()) {
      txns.set(txnId, Object.assign({}, txn));
    }
    categories.clear();
    for (const [name, slot] of snap.categories.entries()) {
      categories.set(name, { income: slot.income, expense: slot.expense });
    }
    incomeCents = snap.incomeCents;
    expenseCents = snap.expenseCents;
    nextSeq = snap.nextSeq;
  }

  return {
    findGoal, hasGoal, hasTxn, checkGoalSlot, checkTxnSlot, checkCategorySlot,
    addGoal, addTxn, netCents, incomeTotal, expenseTotal, goalCount, goalList,
    completeCount, topExpenseCategory, snapshot, restore
  };
}

function summarizeGoals(goalList) {
  let sumTarget = 0;
  let sumFunded = 0;
  let sumGap = 0;
  const values = [];
  for (const goal of goalList) {
    sumTarget += goal.targetCents;
    sumFunded += goal.fundedCents;
    sumGap += gapOf(goal.fundedCents, goal.targetCents);
    values.push(scaleBp(goal.fundedCents, goal.targetCents));
  }
  return { sumTarget, sumFunded, sumGap, values };
}

module.exports = { MAX_GOALS, MAX_TXNS, MAX_CATEGORIES, KIND_INCOME, KIND_EXPENSE,
  createRegistry, summarizeGoals, cloneGoal };
