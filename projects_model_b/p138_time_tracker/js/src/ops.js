"use strict";

const {
  LIMITS, parseUInt, validId, validName, validCategory,
} = require("./lexer");
const { MAX_TASKS, makeTask, validRegistration } = require("./domain");
const { filterCategory, topTasks } = require("./search");
const {
  renderReport, evaluateMetrics, renderRank, renderLeaderboardHeader,
} = require("./metrics");

function errorResult(code) {
  return { ok: false, lines: [`ERR ${code}`], stop: false };
}

function createOperationEngine(registry, journal) {
  function record() {
    journal.record(registry.snapshot());
  }

  function register(args) {
    if (args.length !== 5) {
      return errorResult("SYNTAX");
    }
    const [taskId, name, category, budgetText, alertText] = args;
    if (!validId(taskId) || !validName(name) || !validCategory(category)) {
      return errorResult("SYNTAX");
    }
    const budget = parseUInt(budgetText, LIMITS.maxBudget);
    const alertAt = parseUInt(alertText, LIMITS.maxBudget);
    if (budget === null || alertAt === null) {
      return errorResult("SYNTAX");
    }
    if (budget < 1 || alertAt > budget) {
      return errorResult("RANGE");
    }
    if (registry.has(taskId)) {
      return errorResult("DUPLICATE");
    }
    if (registry.count() >= MAX_TASKS) {
      return errorResult("RANGE");
    }
    const task = makeTask(taskId, name, category, budget, alertAt);
    if (!validRegistration(taskId, name, category, budget, alertAt)) {
      return errorResult("RANGE");
    }
    record();
    registry.add(task);
    return { ok: true, lines: [`OK REGISTER ${taskId}`], stop: false };
  }

  function start(args) {
    if (args.length !== 2) {
      return errorResult("SYNTAX");
    }
    const [taskId, minuteText] = args;
    const minute = parseUInt(minuteText, LIMITS.maxMinute);
    if (!validId(taskId) || minute === null) {
      return errorResult("SYNTAX");
    }
    const task = registry.get(taskId);
    if (task === undefined) {
      return errorResult("NOT_FOUND");
    }
    if (task.running) {
      return errorResult("STATE");
    }
    record();
    task.running = true;
    task.started = minute;
    return { ok: true, lines: [`OK START ${taskId} ${minute}`], stop: false };
  }

  function stop(args) {
    if (args.length !== 2) {
      return errorResult("SYNTAX");
    }
    const [taskId, minuteText] = args;
    const minute = parseUInt(minuteText, LIMITS.maxMinute);
    if (!validId(taskId) || minute === null) {
      return errorResult("SYNTAX");
    }
    const task = registry.get(taskId);
    if (task === undefined) {
      return errorResult("NOT_FOUND");
    }
    if (!task.running) {
      return errorResult("STATE");
    }
    if (minute < task.started) {
      return errorResult("RANGE");
    }
    const elapsed = minute - task.started;
    record();
    task.actual += elapsed;
    task.sessions += 1;
    task.running = false;
    task.started = -1;
    return {
      ok: true,
      lines: [`OK STOP ${taskId} ${elapsed} ${task.actual}`],
      stop: false,
    };
  }

  function remove(args) {
    if (args.length !== 1) {
      return errorResult("SYNTAX");
    }
    const taskId = args[0];
    if (!validId(taskId)) {
      return errorResult("SYNTAX");
    }
    if (!registry.has(taskId)) {
      return errorResult("NOT_FOUND");
    }
    record();
    registry.remove(taskId);
    return { ok: true, lines: [`OK REMOVE ${taskId}`], stop: false };
  }

  function rollback(args) {
    if (args.length !== 1) {
      return errorResult("SYNTAX");
    }
    const requested = parseUInt(args[0], LIMITS.maxRollback);
    if (requested === null) {
      return errorResult("SYNTAX");
    }
    const outcome = journal.rewind(requested);
    if (outcome.applied > 0) {
      registry.restore(outcome.target);
    }
    return {
      ok: true,
      lines: [`OK ROLLBACK ${requested} ${outcome.applied}`],
      stop: false,
    };
  }

  function report(args) {
    if (args.length !== 1) {
      return errorResult("SYNTAX");
    }
    const selector = args[0];
    if (selector === "ALL") {
      return {
        ok: true,
        lines: [evaluateMetrics(registry.allTasks())],
        stop: false,
      };
    }
    if (!validId(selector)) {
      return errorResult("SYNTAX");
    }
    const task = registry.get(selector);
    if (task === undefined) {
      return errorResult("NOT_FOUND");
    }
    return { ok: true, lines: [renderReport(task)], stop: false };
  }

  function leaderboard(args) {
    if (args.length !== 2) {
      return errorResult("SYNTAX");
    }
    const [selector, limitText] = args;
    if (selector !== "ALL" && !validCategory(selector)) {
      return errorResult("SYNTAX");
    }
    const limit = parseUInt(limitText, LIMITS.maxLeaderboard);
    if (limit === null) {
      return errorResult("SYNTAX");
    }
    const eligible = filterCategory(registry.allTasks(), selector);
    const ranked = topTasks(eligible, limit);
    const lines = [renderLeaderboardHeader(selector, ranked.length)];
    for (let index = 0; index < ranked.length; index += 1) {
      lines.push(renderRank(index + 1, ranked[index]));
    }
    return { ok: true, lines, stop: false };
  }

  function handle(command, args) {
    const routes = {
      REGISTER: register,
      START: start,
      STOP: stop,
      REMOVE: remove,
      ROLLBACK: rollback,
      REPORT: report,
      LEADERBOARD: leaderboard,
    };
    const route = routes[command];
    if (route === undefined) {
      return errorResult("UNKNOWN");
    }
    return route(args);
  }

  return { handle };
}

module.exports = { createOperationEngine };
