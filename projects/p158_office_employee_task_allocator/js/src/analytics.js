"use strict";

const store = require("./store");

function formatTask(task) {
  let holder = "-";
  if (task.emp >= 0) {
    holder = String(task.emp);
  }
  return "TASK " + task.id + " " + task.title + " " + task.skill +
    " h=" + task.hours + " p=" + task.priority + " d=" + task.deadline +
    " emp=" + holder + " pct=" + task.pct + " state=" + store.taskState(task);
}

function prioritySum(st) {
  let total = 0;
  for (const task of st.tasks.values()) {
    if (task.emp >= 0 && task.pct < 100) {
      total += task.priority;
    }
  }
  return total;
}

function avgPriorityBp(st) {
  let activeAssigned = 0;
  let total = 0;
  for (const task of st.tasks.values()) {
    if (task.emp >= 0 && task.pct < 100) {
      activeAssigned += 1;
      total += task.priority;
    }
  }
  if (activeAssigned === 0) {
    return 0;
  }
  return Math.floor((total * 100) / activeAssigned);
}

function statsLines(st, day) {
  const emps = store.sortedEmps(st);
  let totalLoad = 0;
  let totalCap = 0;
  let atCap = 0;
  for (const emp of emps) {
    const load = store.empLoad(st, emp.id);
    totalLoad += load;
    totalCap += emp.cap;
    if (load >= emp.cap) {
      atCap += 1;
    }
  }
  let opened = 0;
  let done = 0;
  let unassigned = 0;
  let overdue = 0;
  for (const task of st.tasks.values()) {
    if (task.pct >= 100) {
      done += 1;
      continue;
    }
    opened += 1;
    if (task.emp < 0) {
      unassigned += 1;
    }
    if (task.deadline < day) {
      overdue += 1;
    }
  }
  return [
    "STATS day=" + day,
    "EMP=" + emps.length + " TASK=" + st.tasks.size,
    "OPEN=" + opened + " DONE=" + done + " UNASSIGNED=" + unassigned,
    "OVERDUE=" + overdue + " AT_CAP=" + atCap,
    "LOAD=" + totalLoad + " CAP=" + totalCap + " UTIL=" + store.utilBp(totalLoad, totalCap),
    "PRIORITY=" + prioritySum(st) + " AVG_PRIORITY=" + avgPriorityBp(st)
  ];
}

module.exports = { formatTask, prioritySum, avgPriorityBp, statsLines };
