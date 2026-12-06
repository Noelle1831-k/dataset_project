"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");
const analytics = require("./analytics");

function report(st, toks) {
  if (toks.length < 1) {
    return ["ERR PARSE"];
  }
  const mode = toks[0];
  if (mode === "EMP") {
    if (toks.length === 1) {
      return reportEmps(st);
    }
    if (toks.length === 2) {
      return reportOneEmp(st, toks[1]);
    }
    return ["ERR PARSE"];
  }
  if (mode === "TASKS" && toks.length === 1) {
    return reportTasks(st);
  }
  if (mode === "OVERDUE" && toks.length === 2) {
    return reportOverdue(st, toks[1]);
  }
  if (mode === "RANK" && toks.length === 2) {
    return reportRank(st, toks[1]);
  }
  if (mode === "STATS" && toks.length === 2) {
    return reportStats(st, toks[1]);
  }
  if (mode === "SEARCH" && toks.length === 2) {
    return reportSearch(st, toks[1]);
  }
  return ["ERR UNKNOWN"];
}

function reportEmps(st) {
  const lines = [];
  for (const emp of store.sortedEmps(st)) {
    const load = store.empLoad(st, emp.id);
    const active = store.empActiveCount(st, emp.id);
    const free = emp.cap - load;
    lines.push("EMP " + emp.id + " " + emp.name + " cap=" + emp.cap +
      " load=" + load + " free=" + free + " tasks=" + active +
      " util=" + store.utilBp(load, emp.cap));
  }
  return lines;
}

function reportTasks(st) {
  const lines = [];
  for (const task of store.sortedTasks(st)) {
    lines.push(analytics.formatTask(task));
  }
  return lines;
}

function reportOneEmp(st, tok) {
  const eid = parser.parseInteger(tok);
  if (eid === null) {
    return ["ERR PARSE"];
  }
  const emp = store.findEmp(st, eid);
  if (emp === null) {
    return ["ERR NO_EMP"];
  }
  const load = store.empLoad(st, eid);
  const lines = ["EMP " + eid + " " + emp.name + " load=" + load + "/" + emp.cap +
    " tasks=" + store.empActiveCount(st, eid)];
  const picked = store.empTasks(st, eid);
  picked.sort(function (left, right) {
    if (left.deadline !== right.deadline) {
      return left.deadline - right.deadline;
    }
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    return left.id - right.id;
  });
  for (const task of picked) {
    lines.push(analytics.formatTask(task));
  }
  return lines;
}

function reportOverdue(st, tok) {
  const day = parser.parseInteger(tok);
  if (day === null) {
    return ["ERR PARSE"];
  }
  if (!parser.inRange(day, 0, 100000)) {
    return ["ERR RANGE"];
  }
  const picked = [];
  for (const task of store.sortedTasks(st)) {
    if (task.pct < 100 && task.deadline < day) {
      picked.push(task);
    }
  }
  picked.sort(function (left, right) {
    if (left.deadline !== right.deadline) {
      return left.deadline - right.deadline;
    }
    return left.id - right.id;
  });
  const lines = ["OVERDUE " + day + " count=" + picked.length];
  for (const task of picked) {
    lines.push(analytics.formatTask(task));
  }
  return lines;
}

function reportRank(st, tok) {
  const k = parser.parseInteger(tok);
  if (k === null) {
    return ["ERR PARSE"];
  }
  if (!parser.inRange(k, 1, 1000)) {
    return ["ERR RANGE"];
  }
  return ranking.rankEmps(st, k);
}

function reportStats(st, tok) {
  const day = parser.parseInteger(tok);
  if (day === null) {
    return ["ERR PARSE"];
  }
  if (!parser.inRange(day, 0, 100000)) {
    return ["ERR RANGE"];
  }
  return analytics.statsLines(st, day);
}

function reportSearch(st, tok) {
  if (!parser.isWord(tok, 16)) {
    return ["ERR PARSE"];
  }
  const picked = [];
  for (const task of store.sortedTasks(st)) {
    if (task.skill === tok) {
      picked.push(task);
    }
  }
  picked.sort(function (left, right) {
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    if (left.deadline !== right.deadline) {
      return left.deadline - right.deadline;
    }
    return left.id - right.id;
  });
  const lines = ["SEARCH " + tok + " count=" + picked.length];
  for (const task of picked) {
    lines.push(analytics.formatTask(task));
  }
  return lines;
}

module.exports = {
  report,
  reportEmps,
  reportTasks,
  reportOneEmp,
  reportOverdue,
  reportRank,
  reportStats,
  reportSearch
};
