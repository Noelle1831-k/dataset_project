/* Stateful operations, allocation policy and command validation. */
const dom = require("./domain");
const { collectArgs, missingKey, parseInteger, validName } = require("./lexer");
const { createJournal } = require("./journal");
const { buildReport } = require("./metrics");
const { createRegistry } = require("./registry");
const { filterTasks, renderTask } = require("./search");

function optionalInt(args, key, low, high) {
  if (!Object.prototype.hasOwnProperty.call(args, key)) return low;
  return parseInteger(args[key], low, high);
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function init(tokens) {
    const args = collectArgs(tokens, ["budget", "deadline"]);
    if (args === null || missingKey(args, ["budget", "deadline"])) {
      return ["ERR INIT ARG"];
    }
    const budget = parseInteger(args.budget, 1, 1000000000);
    const deadline = parseInteger(args.deadline, 1, 1000);
    if (budget === null || deadline === null) return ["ERR INIT ARG"];
    if (registry.hasProject()) return ["ERR INIT EXISTS"];
    journal.capture(registry.getState());
    registry.reset(dom.createProject(budget, deadline));
    return [`OK INIT budget=${budget} deadline=${deadline}`];
  }

  function role(tokens) {
    const args = collectArgs(tokens, ["name", "skill", "rate"]);
    if (args === null || missingKey(args, ["name", "skill", "rate"])) {
      return ["ERR ROLE ARG"];
    }
    const skill = parseInteger(args.skill, 1, 20);
    const rate = parseInteger(args.rate, 0, 100);
    if (!validName(args.name) || skill === null || rate === null) {
      return ["ERR ROLE ARG"];
    }
    if (!registry.hasProject()) return ["ERR ROLE INIT"];
    if (registry.role(args.name) !== null) return ["ERR ROLE EXISTS"];
    journal.capture(registry.getState());
    registry.addRole(dom.createRole(args.name, skill, rate));
    return [`OK ROLE name=${args.name} skill=${skill} rate=${rate}`];
  }

  function assign(tokens) {
    const args = collectArgs(tokens, ["id", "role", "effort", "priority", "dep"]);
    if (args === null ||
        missingKey(args, ["id", "role", "effort", "priority"])) {
      return ["ERR ASSIGN ARG"];
    }
    const effort = parseInteger(args.effort, 1, 1000);
    const priority = parseInteger(args.priority, 1, 5);
    let dep = Object.prototype.hasOwnProperty.call(args, "dep") ? args.dep : "-";
    if (!validName(args.id) || !validName(args.role) || effort === null ||
        priority === null) return ["ERR ASSIGN ARG"];
    if (!registry.hasProject()) return ["ERR ASSIGN INIT"];
    if (registry.task(args.id) !== null) return ["ERR ASSIGN ID"];
    if (registry.role(args.role) === null) return ["ERR ASSIGN ROLE"];
    if (dep !== "-") {
      if (!validName(dep) || dep === args.id || registry.task(dep) === null) {
        return ["ERR ASSIGN DEP"];
      }
    } else {
      dep = "";
    }
    journal.capture(registry.getState());
    registry.addTask(dom.createTask(args.id, args.role, effort, priority, dep));
    const shown = dep || "-";
    return [`OK ASSIGN id=${args.id} role=${args.role} effort=${effort} ` +
      `priority=${priority} dep=${shown}`];
  }

  function runTick(state, tickNumber) {
    const used = {};
    for (const name of Object.keys(state.roles)) used[name] = 0;
    const eligible = Object.values(state.tasks).filter((task) =>
      !task.done && dom.dependencyReady(task, state.tasks));
    eligible.sort((left, right) =>
      (right.priority - left.priority) || (left.tid < right.tid ? -1 : 1));
    for (const task of eligible) {
      const roleEntity = state.roles[task.role];
      const available = roleEntity.skill - used[roleEntity.name];
      if (available <= 0) continue;
      const affordable = roleEntity.rate > 0
        ? Math.floor((state.project.budget - state.project.spent) / roleEntity.rate)
        : task.remaining;
      const units = Math.min(available, task.remaining, Math.max(0, affordable));
      if (units <= 0) continue;
      task.remaining -= units;
      used[roleEntity.name] += units;
      roleEntity.worked += units;
      state.project.spent += units * roleEntity.rate;
      if (task.remaining === 0) {
        task.done = true;
        task.doneAt = tickNumber;
      }
    }
  }

  function advance(tokens) {
    const args = collectArgs(tokens, ["ticks"]);
    if (args === null || missingKey(args, ["ticks"])) {
      return ["ERR ADVANCE ARG"];
    }
    const ticks = parseInteger(args.ticks, 1, 100);
    if (ticks === null) return ["ERR ADVANCE ARG"];
    if (!registry.hasProject()) return ["ERR ADVANCE INIT"];
    journal.capture(registry.getState());
    const state = registry.getState();
    for (let offset = 0; offset < ticks; offset += 1) {
      runTick(state, state.project.elapsed + 1);
      state.project.elapsed += 1;
    }
    const counts = registry.counts();
    return [`OK ADVANCE elapsed=${state.project.elapsed}/${state.project.deadline} ` +
      `spent=${state.project.spent}/${state.project.budget} ` +
      `done=${counts.done}/${counts.total}`];
  }

  function undo(tokens) {
    const args = collectArgs(tokens, ["steps"]);
    if (args === null) return ["ERR UNDO ARG"];
    let steps = 1;
    if (Object.prototype.hasOwnProperty.call(args, "steps")) {
      steps = parseInteger(args.steps, 1, 1000);
      if (steps === null) return ["ERR UNDO ARG"];
    }
    if (journal.depth() === 0) return ["ERR UNDO EMPTY"];
    if (!journal.canRestore(steps)) return ["ERR UNDO RANGE"];
    const restored = journal.restore(steps);
    registry.replace(restored);
    const elapsed = restored.project ? restored.project.elapsed : 0;
    return [`OK UNDO steps=${steps} elapsed=${elapsed}`];
  }

  function filter(tokens) {
    const args = collectArgs(tokens, ["status", "role", "id", "min_priority",
      "effort_min", "effort_max", "sort"]);
    if (args === null) return ["ERR FILTER ARG"];
    const status = args.status === undefined ? "all" : args.status;
    if (!dom.validStatus(status)) return ["ERR FILTER ARG"];
    const roleName = args.role || "";
    const tid = args.id || "";
    const minPriority = optionalInt(args, "min_priority", 1, 5);
    const effortMin = optionalInt(args, "effort_min", 0, 1000);
    const effortMax = optionalInt(args, "effort_max", 0, 1000);
    if (minPriority === null || effortMin === null || effortMax === null) {
      return ["ERR FILTER ARG"];
    }
    if (effortMin > effortMax) return ["ERR FILTER ARG"];
    if ((roleName && !validName(roleName)) || (tid && !validName(tid))) {
      return ["ERR FILTER ARG"];
    }
    if (!registry.hasProject()) return ["ERR FILTER INIT"];
    const sortKey = args.sort === undefined ? "priority" : args.sort;
    if (!["priority", "id", "remaining", "status"].includes(sortKey)) {
      return ["ERR FILTER ARG"];
    }
    const found = filterTasks(registry.getState(), status, roleName, tid,
      minPriority, effortMin, effortMax, sortKey);
    const lines = [`OK FILTER count=${found.length}`];
    for (const task of found) lines.push(renderTask(registry.getState(), task));
    lines.push("END");
    return lines;
  }

  function report(tokens) {
    if (collectArgs(tokens, []) === null) return ["ERR REPORT ARG"];
    if (!registry.hasProject()) return ["ERR REPORT INIT"];
    return buildReport(registry.getState());
  }

  return { init, role, assign, advance, undo, filter, report };
}

module.exports = { createOperationEngine, optionalInt };
