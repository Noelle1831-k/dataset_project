'use strict';

const { ProtocolError, needInt, needStr, optInt, optStr, rejectExtra } = require('./lexer');
const { ALERT_THRESHOLDS, validateAmount, validateCategory, validateDue,
  validateId, validateStatus, validateTarget } = require('./domain');
const { createRegistry, KIND_INCOME, KIND_EXPENSE } = require('./registry');
const { createJournal } = require('./journal');
const metrics = require('./metrics');
const search = require('./search');

const REPORT_SCOPES = ['all', 'goals'];

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  const thresholds = ALERT_THRESHOLDS.slice();

  function applyIncome(fields) {
    rejectExtra(fields, ['id', 'amount', 'category']);
    const txnId = validateId(needStr(fields, 'id'));
    const amount = validateAmount(needInt(fields, 'amount'));
    const category = validateCategory(needStr(fields, 'category'));
    if (registry.hasTxn(txnId)) {
      throw new ProtocolError('DUP_ID');
    }
    registry.checkTxnSlot();
    registry.checkCategorySlot(category);
    journal.capture(registry);
    registry.addTxn(txnId, amount, category, KIND_INCOME);
    return [metrics.formatIncome(txnId, amount, registry.incomeTotal(), registry.netCents())];
  }

  function applyExpense(fields) {
    rejectExtra(fields, ['id', 'amount', 'category']);
    const txnId = validateId(needStr(fields, 'id'));
    const amount = validateAmount(needInt(fields, 'amount'));
    const category = validateCategory(needStr(fields, 'category'));
    if (registry.hasTxn(txnId)) {
      throw new ProtocolError('DUP_ID');
    }
    registry.checkTxnSlot();
    registry.checkCategorySlot(category);
    journal.capture(registry);
    registry.addTxn(txnId, amount, category, KIND_EXPENSE);
    return [metrics.formatExpense(txnId, amount, registry.expenseTotal(), registry.netCents())];
  }

  function applyGoal(fields) {
    rejectExtra(fields, ['id', 'target', 'due']);
    const goalId = validateId(needStr(fields, 'id'));
    const target = validateTarget(needInt(fields, 'target'));
    const due = validateDue(needInt(fields, 'due'));
    if (registry.hasGoal(goalId)) {
      throw new ProtocolError('DUP_ID');
    }
    registry.checkGoalSlot();
    journal.capture(registry);
    const goal = registry.addGoal(goalId, target, due);
    return [metrics.formatGoal(goal)];
  }

  function applyFund(fields) {
    rejectExtra(fields, ['id', 'amount']);
    const goal = registry.findGoal(validateId(needStr(fields, 'id')));
    const amount = validateAmount(needInt(fields, 'amount'));
    const before = goal.progressBp();
    journal.capture(registry);
    goal.fundedCents += amount;
    const after = goal.progressBp();
    const lines = [metrics.formatFund(goal, amount)];
    for (const threshold of thresholds) {
      if (before < threshold && threshold <= after) {
        lines.push(metrics.formatAlert(goal.goalId, threshold));
      }
    }
    return lines;
  }

  function applyReport(fields) {
    rejectExtra(fields, ['id', 'scope']);
    const goalId = optStr(fields, 'id');
    const scope = optStr(fields, 'scope');
    if (goalId !== undefined && scope !== undefined) {
      throw new ProtocolError('SYNTAX');
    }
    if (goalId !== undefined) {
      return [metrics.formatReport(registry.findGoal(validateId(goalId)))];
    }
    if (scope === undefined) {
      throw new ProtocolError('SYNTAX');
    }
    if (!REPORT_SCOPES.includes(scope)) {
      throw new ProtocolError('RANGE');
    }
    return [metrics.formatSummary(registry)];
  }

  function applyLeaderboard(fields) {
    rejectExtra(fields, ['sort', 'top', 'status', 'min_bp']);
    const sortKey = needStr(fields, 'sort');
    if (!search.SORT_KEYS.includes(sortKey)) {
      throw new ProtocolError('RANGE');
    }
    const top = needInt(fields, 'top');
    if (top < 1) {
      throw new ProtocolError('RANGE');
    }
    const status = optStr(fields, 'status');
    if (status !== undefined) {
      validateStatus(status);
    }
    const minBp = optInt(fields, 'min_bp');
    if (minBp !== undefined && (minBp < 0 || minBp > 10000)) {
      throw new ProtocolError('RANGE');
    }
    const board = search.buildLeaderboard(registry.goalList(), sortKey, top, status, minBp);
    return search.formatLeaderboard(sortKey, top, board.count, board.rows);
  }

  function applyRollback(fields) {
    rejectExtra(fields, ['n']);
    const steps = needInt(fields, 'n');
    if (steps < 1) {
      throw new ProtocolError('RANGE');
    }
    const restored = journal.rollback(registry, steps);
    return [metrics.formatRollback(steps, restored, registry.goalCount(), registry.netCents())];
  }

  const handlers = {
    INCOME: applyIncome,
    EXPENSE: applyExpense,
    GOAL: applyGoal,
    FUND: applyFund,
    REPORT: applyReport,
    LEADERBOARD: applyLeaderboard,
    ROLLBACK: applyRollback
  };

  function handle(verb, fields) {
    const handler = handlers[verb];
    if (handler === undefined) {
      return { ok: false, code: 'UNKNOWN', lines: [], stop: false };
    }
    try {
      return { ok: true, code: '', lines: handler(fields), stop: false };
    } catch (err) {
      if (err !== null && typeof err === 'object' && err.isProtocol) {
        return { ok: false, code: err.code, lines: [], stop: false };
      }
      throw err;
    }
  }

  return { handle, registry, journal, thresholds };
}

module.exports = { createEngine, REPORT_SCOPES };
