"use strict";

const { Task } = require("./store");
const { toInt, parseRange, parsePositive, parseFlag, validName } = require("./parser");

function applySetday(store, hist, args) {
  if (args.length !== 2) {
    return "ERR E_ARG";
  }
  const work = toInt(args[0]);
  const brk = toInt(args[1]);
  if (work === null || brk === null) {
    return "ERR E_ARG";
  }
  if (work < 0 || brk < 0 || brk > work) {
    return "ERR E_RANGE";
  }
  hist.push("SETDAY", store);
  store.work = work;
  store.brk = brk;
  store.applied += 1;
  return "OK " + work + " " + brk;
}

function applyAdd(store, hist, args) {
  if (args.length < 4 || args.length > 5) {
    return "ERR E_ARG";
  }
  const tid = parsePositive(args[0]);
  if (tid === null) {
    return "ERR E_ARG";
  }
  const name = args[1];
  if (!validName(name)) {
    return "ERR E_ARG";
  }
  const dur = toInt(args[2]);
  const prio = parseRange(args[3], 1, 9);
  if (dur === null || prio === null) {
    return "ERR E_ARG";
  }
  let fixed = 0;
  if (args.length === 5) {
    const flag = parseFlag(args[4]);
    if (flag === null) {
      return "ERR E_ARG";
    }
    fixed = flag;
  }
  if (dur <= 0 || dur > store.work) {
    return "ERR E_RANGE";
  }
  if (store.has(tid)) {
    return "ERR E_DUP";
  }
  if (store.size() >= store.limit) {
    return "ERR E_FULL";
  }
  const task = new Task(tid, name, dur, prio, fixed);
  hist.push("ADD", store);
  if (!store.insert(task)) {
    return "ERR E_FULL";
  }
  store.applied += 1;
  return "OK " + tid;
}

function applyUpd(store, hist, args) {
  if (args.length !== 3) {
    return "ERR E_ARG";
  }
  const tid = parsePositive(args[0]);
  const dur = toInt(args[1]);
  const prio = parseRange(args[2], 1, 9);
  if (tid === null || dur === null || prio === null) {
    return "ERR E_ARG";
  }
  const task = store.get(tid);
  if (task === null) {
    return "ERR E_NOID";
  }
  if (dur <= 0 || dur > store.work) {
    return "ERR E_RANGE";
  }
  hist.push("UPD", store);
  task.dur = dur;
  task.prio = prio;
  store.applied += 1;
  return "OK " + tid;
}

function applyDel(store, hist, args) {
  if (args.length !== 1) {
    return "ERR E_ARG";
  }
  const tid = parsePositive(args[0]);
  if (tid === null) {
    return "ERR E_ARG";
  }
  if (!store.has(tid)) {
    return "ERR E_NOID";
  }
  hist.push("DEL", store);
  store.remove(tid);
  store.applied += 1;
  return "OK " + tid;
}

function dispatchMutation(store, hist, cmd, args) {
  if (cmd === "SETDAY") {
    return applySetday(store, hist, args);
  }
  if (cmd === "ADD") {
    return applyAdd(store, hist, args);
  }
  if (cmd === "UPD") {
    return applyUpd(store, hist, args);
  }
  if (cmd === "DEL") {
    return applyDel(store, hist, args);
  }
  return null;
}

function isMutation(cmd) {
  return cmd === "SETDAY" || cmd === "ADD" || cmd === "UPD" || cmd === "DEL";
}

module.exports = { dispatchMutation, isMutation };
