"use strict";

const { parseDate, parseField, parseInteger, parseName, parseChrono, parseUid } = require("./parser");
const { Action, Log, MAX_LOGS, MAX_DURATION, MIN_DURATION, copyLog, normDuration,
        readField, writeField } = require("./store");
const { KIND_CREATE, KIND_DELETE, KIND_UPDATE, record } = require("./history");

const FIELD_DATE = 6;

function err(code) {
  console.log("ERR " + code);
}

function inRange(field, value) {
  if (field === 1 || field === 2) {
    return value >= 0 && value <= 1439;
  }
  if (field === 3) {
    return value >= 1 && value <= 100;
  }
  if (field === 4) {
    return value >= 0 && value <= 600;
  }
  if (field === 5) {
    return value >= 0 && value <= 240;
  }
  return false;
}

function handleUser(world, toks) {
  if (toks.length !== 5) {
    err("SYNTAX");
    return;
  }
  const uid = parseUid(toks[1]);
  if (uid === null) {
    err("ARGS");
    return;
  }
  const name = parseName(toks[2]);
  if (name === null) {
    err("ARGS");
    return;
  }
  const target = parseInteger(toks[3]);
  if (target === null) {
    err("SYNTAX");
    return;
  }
  if (target < 240 || target > 600) {
    err("DOMAIN");
    return;
  }
  const chrono = parseChrono(toks[4]);
  if (chrono === null) {
    err("ARGS");
    return;
  }
  if (world.findUser(uid) !== null) {
    err("EXISTS");
    return;
  }
  world.register(uid, name, target, chrono);
  console.log("OK USER " + uid);
}

function handleLog(world, toks) {
  if (toks.length !== 9) {
    err("SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    err("NOENT");
    return;
  }
  const lid = parseInteger(toks[2]);
  if (lid === null) {
    err("SYNTAX");
    return;
  }
  if (lid < 1 || lid > 99999) {
    err("DOMAIN");
    return;
  }
  const date = parseDate(toks[3]);
  if (date === null) {
    err("ARGS");
    return;
  }
  const nums = [];
  for (let index = 4; index < 9; index += 1) {
    nums.push(parseInteger(toks[index]));
  }
  for (const value of nums) {
    if (value === null) {
      err("SYNTAX");
      return;
    }
  }
  const bed = nums[0];
  const wake = nums[1];
  const quality = nums[2];
  const caffeine = nums[3];
  const exercise = nums[4];
  const dur = normDuration(bed, wake);
  let valid = bed >= 0 && bed <= 1439 && wake >= 0 && wake <= 1439;
  valid = valid && dur >= MIN_DURATION && dur <= MAX_DURATION;
  valid = valid && quality >= 1 && quality <= 100;
  valid = valid && caffeine >= 0 && caffeine <= 600;
  valid = valid && exercise >= 0 && exercise <= 240;
  if (!valid) {
    err("DOMAIN");
    return;
  }
  if (user.findLog(lid) !== null) {
    err("EXISTS");
    return;
  }
  if (user.logs.length >= MAX_LOGS) {
    err("FULL");
    return;
  }
  user.logs.push(new Log(lid, date, bed, wake, quality, caffeine, exercise));
  record(user, new Action(KIND_CREATE, lid));
  console.log("OK LOG " + user.uid + " " + lid);
}

function handleUpd(world, toks) {
  if (toks.length !== 5) {
    err("SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    err("NOENT");
    return;
  }
  const lid = parseInteger(toks[2]);
  if (lid === null) {
    err("SYNTAX");
    return;
  }
  const field = parseField(toks[3]);
  if (field === null) {
    err("ARGS");
    return;
  }
  const log = user.findLog(lid);
  if (log === null) {
    err("NOENT");
    return;
  }
  const snap = copyLog(log);
  if (field === FIELD_DATE) {
    const date = parseDate(toks[4]);
    if (date === null) {
      err("ARGS");
      return;
    }
    log.date = date;
  } else {
    const value = parseInteger(toks[4]);
    if (value === null) {
      err("SYNTAX");
      return;
    }
    if (!inRange(field, value)) {
      err("DOMAIN");
      return;
    }
    const old = readField(log, field);
    writeField(log, field, value);
    if ((field === 1 || field === 2) && !(log.duration() >= MIN_DURATION && log.duration() <= MAX_DURATION)) {
      writeField(log, field, old);
      err("DOMAIN");
      return;
    }
  }
  record(user, new Action(KIND_UPDATE, lid, field, snap));
  console.log("OK UPD " + user.uid + " " + lid);
}

function handleDel(world, toks) {
  if (toks.length !== 3) {
    err("SYNTAX");
    return;
  }
  const user = world.findUser(toks[1]);
  if (user === null) {
    err("NOENT");
    return;
  }
  const lid = parseInteger(toks[2]);
  if (lid === null) {
    err("SYNTAX");
    return;
  }
  const index = user.indexOf(lid);
  if (index < 0) {
    err("NOENT");
    return;
  }
  const snap = copyLog(user.logs[index]);
  user.logs.splice(index, 1);
  record(user, new Action(KIND_DELETE, lid, 0, snap));
  console.log("OK DEL " + user.uid + " " + lid);
}

module.exports = { handleUser, handleLog, handleUpd, handleDel };
