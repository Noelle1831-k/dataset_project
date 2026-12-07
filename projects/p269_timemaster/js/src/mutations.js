"use strict";

const store = require("./store");
const history = require("./history");
const ranking = require("./ranking");
const parser = require("./parser");

function addTask(state, stack, args) {
  if (args.length !== 5) {
    return ["ERR ARGS"];
  }
  const id = args[0];
  if (!parser.isId(id)) {
    return ["ERR ID"];
  }
  const prio = parser.parseInteger(args[1], 1, 5);
  if (!prio.ok) {
    return ["ERR PRIO"];
  }
  const minutes = parser.parseInteger(args[2], 1, 1440);
  if (!minutes.ok) {
    return ["ERR MINUTES"];
  }
  const deadline = parser.parseInteger(args[3], 1, 365);
  if (!deadline.ok) {
    return ["ERR DEADLINE"];
  }
  if (!parser.isTag(args[4])) {
    return ["ERR TAG"];
  }
  if (store.findTask(state, id) !== null) {
    return ["ERR DUP_ID"];
  }
  history.push(stack, state, "ADD");
  state.tasks.push(store.makeTask(id, prio.value, minutes.value, deadline.value, args[4]));
  return ["OK ADD " + id];
}

function updateTask(state, stack, args) {
  if (args.length !== 4) {
    return ["ERR ARGS"];
  }
  const id = args[0];
  if (!parser.isId(id)) {
    return ["ERR ID"];
  }
  const prio = parser.parseInteger(args[1], 1, 5);
  if (!prio.ok) {
    return ["ERR PRIO"];
  }
  const minutes = parser.parseInteger(args[2], 1, 1440);
  if (!minutes.ok) {
    return ["ERR MINUTES"];
  }
  const deadline = parser.parseInteger(args[3], 1, 365);
  if (!deadline.ok) {
    return ["ERR DEADLINE"];
  }
  const task = store.findTask(state, id);
  if (task === null) {
    return ["ERR NO_ID"];
  }
  history.push(stack, state, "UPDATE");
  task.prio = prio.value;
  task.minutes = minutes.value;
  task.deadline = deadline.value;
  task.spent = 0;
  task.rem = minutes.value;
  task.state = store.ACTIVE;
  return ["OK UPDATE " + id];
}

function deleteTask(state, stack, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const id = args[0];
  if (!parser.isId(id)) {
    return ["ERR ID"];
  }
  let index = -1;
  for (let i = 0; i < state.tasks.length; i += 1) {
    if (state.tasks[i].id === id) {
      index = i;
      break;
    }
  }
  if (index < 0) {
    return ["ERR NO_ID"];
  }
  history.push(stack, state, "DEL");
  state.tasks.splice(index, 1);
  return ["OK DEL " + id];
}

function simulateDay(state) {
  const cands = ranking.orderActive(state);
  let avail = state.capacity;
  let alloc = 0;
  let done = 0;
  let gain = 0;
  let head = 0;
  while (avail > 0 && head < cands.length) {
    const task = cands[head];
    const take = task.rem < avail ? task.rem : avail;
    task.rem -= take;
    task.spent += take;
    gain += take * task.prio;
    avail -= take;
    alloc += take;
    if (task.rem === 0) {
      task.state = store.DONE;
      done += 1;
      gain += 200;
      head += 1;
    }
  }
  return { alloc: alloc, done: done, gain: gain };
}

function stepDays(state, stack, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const days = parser.parseInteger(args[0], 1, 365);
  if (!days.ok) {
    return ["ERR DAYS"];
  }
  history.push(stack, state, "STEP");
  let totalAlloc = 0;
  let totalDone = 0;
  let totalLate = 0;
  for (let d = 0; d < days.value; d += 1) {
    const daily = simulateDay(state);
    totalAlloc += daily.alloc;
    totalDone += daily.done;
    let gain = daily.gain;
    for (let i = 0; i < state.tasks.length; i += 1) {
      const task = state.tasks[i];
      if (task.state === store.ACTIVE && task.deadline <= state.day) {
        task.state = store.MISSED;
        totalLate += 1;
        gain -= 300;
      }
    }
    state.score += gain;
    state.used = daily.alloc;
    state.day += 1;
  }
  return ["OK STEP " + days.value + " " + totalAlloc + " " + totalDone + " " +
    totalLate + " " + state.score];
}

module.exports = { addTask, updateTask, deleteTask, simulateDay, stepDays };
