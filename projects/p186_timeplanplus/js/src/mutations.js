'use strict';

const { parseBounded, parseId } = require('./parser');
const {
  ADD_FIELDS,
  FIELD_LIMITS,
  findTask,
  habitEntry,
  makeTask,
  taskStatus,
} = require('./store');

function err(code) {
  return 'ERR ' + code;
}

function doAdd(state, args) {
  if (args.length !== 5) {
    return err('BAD_ARGS');
  }
  const idResult = parseId(args[0]);
  if (idResult.code !== null) {
    return err(idResult.code);
  }
  const values = [];
  for (let offset = 1; offset < 5; offset += 1) {
    const field = ADD_FIELDS[offset - 1];
    const limits = FIELD_LIMITS[field];
    const parsed = parseBounded(args[offset], limits[0], limits[1]);
    if (parsed.code !== null) {
      return err(parsed.code);
    }
    values.push(parsed.value);
  }
  if (findTask(state, idResult.value) !== null) {
    return err('DUP_ID');
  }
  state.tasks.set(idResult.value, makeTask(values[0], values[1], values[2], values[3]));
  return 'OK ADD ' + idResult.value + ' ' + values[0] + ' ' + values[1] + ' '
    + values[2] + ' ' + values[3];
}

function doUpd(state, args) {
  if (args.length !== 3) {
    return err('BAD_ARGS');
  }
  const idResult = parseId(args[0]);
  if (idResult.code !== null) {
    return err(idResult.code);
  }
  const task = findTask(state, idResult.value);
  if (task === null) {
    return err('NO_ID');
  }
  const field = args[1];
  if (!Object.prototype.hasOwnProperty.call(FIELD_LIMITS, field)) {
    return err('BAD_FIELD');
  }
  let high = FIELD_LIMITS[field][1];
  const low = FIELD_LIMITS[field][0];
  if (field === 'done') {
    high = task.dur;
  }
  const parsed = parseBounded(args[2], low, high);
  if (parsed.code !== null) {
    return err(parsed.code);
  }
  if (field === 'dur' && parsed.value < task.done) {
    return err('BAD_RANGE');
  }
  task[field] = parsed.value;
  return 'OK UPD ' + idResult.value + ' ' + field + ' ' + parsed.value;
}

function doDel(state, args) {
  if (args.length !== 1) {
    return err('BAD_ARGS');
  }
  const idResult = parseId(args[0]);
  if (idResult.code !== null) {
    return err(idResult.code);
  }
  if (findTask(state, idResult.value) === null) {
    return err('NO_ID');
  }
  state.tasks.delete(idResult.value);
  return 'OK DEL ' + idResult.value;
}

function doLog(state, args) {
  if (args.length !== 2) {
    return err('BAD_ARGS');
  }
  const idResult = parseId(args[0]);
  if (idResult.code !== null) {
    return err(idResult.code);
  }
  const parsed = parseBounded(args[1], 1, 100000);
  if (parsed.code !== null) {
    return err(parsed.code);
  }
  const task = findTask(state, idResult.value);
  if (task === null) {
    return err('NO_ID');
  }
  if (task.done >= task.dur) {
    return err('ALREADY_DONE');
  }
  task.done += parsed.value;
  if (task.done > task.dur) {
    task.done = task.dur;
  }
  return 'OK LOG ' + idResult.value + ' ' + task.done + ' ' + task.dur
    + ' ' + taskStatus(task);
}

function doHabit(state, args) {
  if (args.length !== 2) {
    return err('BAD_ARGS');
  }
  const nameResult = parseId(args[0]);
  if (nameResult.code !== null) {
    return err(nameResult.code);
  }
  const parsed = parseBounded(args[1], -1000, 1000);
  if (parsed.code !== null) {
    return err(parsed.code);
  }
  const delta = parsed.value;
  if (delta === 0) {
    return err('BAD_RANGE');
  }
  const entry = habitEntry(state, nameResult.value);
  entry.count += delta;
  if (entry.count < 0) {
    entry.count = 0;
  }
  if (delta > 0) {
    entry.streak += 1;
    if (entry.streak > entry.best) {
      entry.best = entry.streak;
    }
  } else {
    entry.streak = 0;
  }
  return 'OK HABIT ' + nameResult.value + ' ' + entry.count + ' '
    + entry.streak + ' ' + entry.best;
}

module.exports = {
  doAdd,
  doUpd,
  doDel,
  doLog,
  doHabit,
};
