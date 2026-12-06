"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function addEmp(st, toks, hist) {
  if (toks.length !== 4) {
    return "ERR PARSE";
  }
  const eid = parser.parseInteger(toks[0]);
  const cap = parser.parseInteger(toks[3]);
  const nameOk = parser.isWord(toks[1], 24);
  const skills = parser.parseSkills(toks[2]);
  if (eid === null || cap === null || !nameOk || skills === null) {
    return "ERR PARSE";
  }
  if (!parser.inRange(eid, 1, 1000000) || !parser.inRange(cap, 1, 10000)) {
    return "ERR RANGE";
  }
  if (store.findEmp(st, eid) !== null) {
    return "ERR DUP_EMP";
  }
  if (store.empCount(st) >= store.MAX_EMPS) {
    return "ERR FULL";
  }
  const emp = { id: eid, name: toks[1], skills: skills, cap: cap };
  store.insertEmp(st, emp);
  history.record(hist, { kind: "EMP", id: eid });
  return "OK EMP " + eid + " " + toks[1] + " cap=" + cap + " skills=" + skills.length;
}

function addTask(st, toks, hist) {
  if (toks.length !== 6) {
    return "ERR PARSE";
  }
  const tid = parser.parseInteger(toks[0]);
  const hours = parser.parseInteger(toks[3]);
  const prio = parser.parseInteger(toks[4]);
  const deadline = parser.parseInteger(toks[5]);
  const titleOk = parser.isWord(toks[1], 32);
  const skillOk = parser.isWord(toks[2], 16);
  if (tid === null || hours === null || prio === null || deadline === null) {
    return "ERR PARSE";
  }
  if (!titleOk || !skillOk) {
    return "ERR PARSE";
  }
  if (!parser.inRange(tid, 1, 1000000) || !parser.inRange(hours, 1, 1000)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(prio, 1, 5) || !parser.inRange(deadline, 0, 100000)) {
    return "ERR RANGE";
  }
  if (store.findTask(st, tid) !== null) {
    return "ERR DUP_TASK";
  }
  if (store.taskCount(st) >= store.MAX_TASKS) {
    return "ERR FULL";
  }
  const task = {
    id: tid,
    title: toks[1],
    skill: toks[2],
    hours: hours,
    priority: prio,
    deadline: deadline,
    emp: -1,
    pct: 0
  };
  store.insertTask(st, task);
  history.record(hist, { kind: "TASK", id: tid });
  return "OK TASK " + tid + " title=" + toks[1] + " skill=" + toks[2] +
    " h=" + hours + " p=" + prio + " d=" + deadline;
}

function assignTask(st, toks, hist) {
  if (toks.length !== 2) {
    return "ERR PARSE";
  }
  const tid = parser.parseInteger(toks[0]);
  const eid = parser.parseInteger(toks[1]);
  if (tid === null || eid === null) {
    return "ERR PARSE";
  }
  const task = store.findTask(st, tid);
  if (task === null) {
    return "ERR NO_TASK";
  }
  const emp = store.findEmp(st, eid);
  if (emp === null) {
    return "ERR NO_EMP";
  }
  if (task.pct >= 100) {
    return "ERR DONE";
  }
  if (task.emp === eid) {
    return "ERR ALREADY";
  }
  if (!store.empHasSkill(emp, task.skill)) {
    return "ERR SKILL";
  }
  const loadNow = store.empLoad(st, eid);
  if (loadNow + task.hours > emp.cap) {
    return "ERR CAPACITY";
  }
  const prevEmp = task.emp;
  task.emp = eid;
  history.record(hist, { kind: "ASSIGN", id: tid, prevEmp: prevEmp });
  const after = store.empLoad(st, eid);
  return "OK ASSIGN T" + tid + " -> E" + eid + " util=" + store.utilBp(after, emp.cap);
}

function moveTask(st, toks, hist) {
  if (toks.length !== 1) {
    return "ERR PARSE";
  }
  const tid = parser.parseInteger(toks[0]);
  if (tid === null) {
    return "ERR PARSE";
  }
  const task = store.findTask(st, tid);
  if (task === null) {
    return "ERR NO_TASK";
  }
  if (task.emp < 0) {
    return "ERR NOT_ASSIGNED";
  }
  const prevEmp = task.emp;
  task.emp = -1;
  history.record(hist, { kind: "MOVE", id: tid, prevEmp: prevEmp });
  return "OK MOVE T" + tid + " free";
}

function progressTask(st, toks, hist) {
  if (toks.length !== 2) {
    return "ERR PARSE";
  }
  const tid = parser.parseInteger(toks[0]);
  const pct = parser.parseInteger(toks[1]);
  if (tid === null || pct === null) {
    return "ERR PARSE";
  }
  const task = store.findTask(st, tid);
  if (task === null) {
    return "ERR NO_TASK";
  }
  if (!parser.inRange(pct, 0, 100)) {
    return "ERR RANGE";
  }
  if (task.emp < 0) {
    return "ERR NOT_ASSIGNED";
  }
  if (pct <= task.pct) {
    return "ERR STATE";
  }
  const prevPct = task.pct;
  task.pct = pct;
  history.record(hist, { kind: "PROG", id: tid, prevPct: prevPct });
  return "OK PROG T" + tid + " pct=" + pct + " state=" + store.taskState(task);
}

module.exports = {
  addEmp,
  addTask,
  assignTask,
  moveTask,
  progressTask
};
