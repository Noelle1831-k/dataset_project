const history = require("./history");
const store = require("./store");

const PROGRAMS = {
  1: [50, 4, 2],
  2: [100, 7, 3],
  3: [150, 10, 5],
};

class MutationError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function record(state, label) {
  history.record(state, label);
}

function hire(state, empId, role, skill, wage) {
  if (store.findEmployee(state, empId) !== null) {
    throw new MutationError("DUP");
  }
  if (state.employees.length >= state.capacity) {
    throw new MutationError("CAP");
  }
  record(state, "HIRE");
  state.employees.push(new store.Employee(empId, role, skill, wage));
}

function assign(state, empId, task, priority, effort) {
  const emp = store.findEmployee(state, empId);
  if (emp === null) {
    throw new MutationError("NOEMP");
  }
  if (emp.task !== "-") {
    throw new MutationError("BUSY");
  }
  record(state, "ASSIGN");
  emp.task = task;
  emp.priority = priority;
  emp.effort = effort;
}

function feedback(state, empId, delta) {
  const emp = store.findEmployee(state, empId);
  if (emp === null) {
    throw new MutationError("NOEMP");
  }
  record(state, "FEEDBACK");
  emp.perf = Math.min(100, Math.max(0, emp.perf + delta));
  return emp.perf;
}

function train(state, empId, program) {
  const emp = store.findEmployee(state, empId);
  if (emp === null) {
    throw new MutationError("NOEMP");
  }
  const gains = PROGRAMS[program];
  const cost = gains[0];
  const skillGain = gains[1];
  const perfGain = gains[2];
  if (state.budget < cost) {
    throw new MutationError("BUDGET");
  }
  record(state, "TRAIN");
  state.budget -= cost;
  emp.trainings += 1;
  emp.skill = Math.min(100, emp.skill + skillGain);
  emp.perf = Math.min(100, emp.perf + perfGain);
  return emp.skill;
}

function fire(state, empId) {
  const emp = store.findEmployee(state, empId);
  if (emp === null) {
    throw new MutationError("NOEMP");
  }
  record(state, "FIRE");
  store.removeEmployee(state, empId);
}

function tick(state) {
  const payroll = store.totalWage(state);
  if (payroll > state.budget) {
    throw new MutationError("BUDGET");
  }
  record(state, "TICK");
  let completedNow = 0;
  for (const emp of state.employees) {
    if (emp.task !== "-") {
      const progress = 1 + Math.floor(emp.skill / 20);
      if (emp.effort <= progress) {
        const oldPriority = emp.priority;
        emp.task = "-";
        emp.priority = 0;
        emp.effort = 0;
        emp.completed += 1;
        emp.perf = Math.min(100, emp.perf + 2 + oldPriority * 2);
        completedNow += 1;
      } else {
        emp.effort -= progress;
      }
    } else {
      emp.perf = Math.max(0, emp.perf - 1);
    }
  }
  state.budget -= payroll;
  state.step += 1;
  return completedNow;
}

module.exports = {
  PROGRAMS,
  MutationError,
  hire,
  assign,
  feedback,
  train,
  fire,
  tick,
};
