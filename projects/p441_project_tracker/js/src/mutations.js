"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

const ACT_LIMIT = 1000000;
const EST_LIMIT = 1000000;

function err(code) {
  return "ERR " + code;
}

function cmdAdd(toks) {
  if (toks.length !== 6) {
    return err("ARG");
  }
  const tid = toks[1];
  const project = toks[2];
  if (!parser.validId(tid) || !parser.validProject(project)) {
    return err("ARG");
  }
  const pri = parser.parseRange(toks[3], 1, 5);
  if (pri === null) {
    return err("RANGE");
  }
  const est = parser.parseRange(toks[4], 0, EST_LIMIT);
  if (est === null) {
    return err("RANGE");
  }
  const assignee = toks[5];
  if (!parser.validAssignee(assignee)) {
    return err("ARG");
  }
  if (store.findIndex(tid) >= 0) {
    return err("DUP");
  }
  const rec = store.newTask(tid, project, pri, est, assignee);
  if (!store.insertTask(rec)) {
    return err("CAP");
  }
  history.record("ADD", null, tid);
  return "OK ADD " + tid;
}

function cmdSet(toks) {
  if (toks.length !== 3) {
    return err("ARG");
  }
  const tid = toks[1];
  const status = toks[2];
  if (!parser.validId(tid) || !parser.validStatus(status)) {
    return err("ARG");
  }
  const task = store.find(tid);
  if (task === null) {
    return err("NOTFOUND");
  }
  const cur = task.status;
  const forward = (cur === "TODO" && status === "DOING") || (cur === "DOING" && status === "DONE");
  if (!forward) {
    return err("STATE");
  }
  history.record("SET", task, tid);
  task.status = status;
  task.revs += 1;
  return "OK SET " + tid + " " + status;
}

function cmdAssign(toks) {
  if (toks.length !== 3) {
    return err("ARG");
  }
  const tid = toks[1];
  const who = toks[2];
  if (!parser.validId(tid) || !parser.validAssignee(who)) {
    return err("ARG");
  }
  const task = store.find(tid);
  if (task === null) {
    return err("NOTFOUND");
  }
  if (task.assignee === who) {
    return err("STATE");
  }
  history.record("ASSIGN", task, tid);
  task.assignee = who;
  task.revs += 1;
  return "OK ASSIGN " + tid + " " + who;
}

function cmdLog(toks) {
  if (toks.length !== 3) {
    return err("ARG");
  }
  const tid = toks[1];
  if (!parser.validId(tid)) {
    return err("ARG");
  }
  const ms = parser.parseRange(toks[2], 1, ACT_LIMIT);
  if (ms === null) {
    return err("RANGE");
  }
  const task = store.find(tid);
  if (task === null) {
    return err("NOTFOUND");
  }
  if (task.status === "TODO") {
    return err("STATE");
  }
  const next = task.act + ms;
  if (next > ACT_LIMIT) {
    return err("RANGE");
  }
  history.record("LOG", task, tid);
  task.act = next;
  return "OK LOG " + tid + " " + next;
}

function cmdDel(toks) {
  if (toks.length !== 2) {
    return err("ARG");
  }
  const tid = toks[1];
  if (!parser.validId(tid)) {
    return err("ARG");
  }
  const task = store.find(tid);
  if (task === null) {
    return err("NOTFOUND");
  }
  history.record("DEL", task, tid);
  store.removeById(tid);
  return "OK DEL " + tid + " " + store.totalTasks();
}

function cmdUndo(toks) {
  if (toks.length > 2) {
    return err("ARG");
  }
  let n = 1;
  if (toks.length === 2) {
    n = parser.parseRange(toks[1], 1, 1000);
    if (n === null) {
      return err("RANGE");
    }
  }
  const result = history.undo(n);
  if (result === null) {
    return err("EMPTY");
  }
  return "OK UNDO " + result[0] + " " + result[1];
}

module.exports = {
  err,
  cmdAdd,
  cmdSet,
  cmdAssign,
  cmdLog,
  cmdDel,
  cmdUndo,
};
