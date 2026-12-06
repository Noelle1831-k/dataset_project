"use strict";

const MAX_LOGS = 256;
const MAX_HIST = 64;
const MIN_DURATION = 60;
const MAX_DURATION = 900;
const CHRONO_IDEAL = [1290, 1350, 1410];

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function normDuration(bed, wake) {
  let span = wake - bed;
  if (span < 0) {
    span += 1440;
  }
  return span;
}

function chronoIdeal(chrono) {
  return CHRONO_IDEAL[chrono];
}

class Log {
  constructor(lid, date, bed, wake, quality, caffeine, exercise) {
    this.lid = lid;
    this.date = date;
    this.bed = bed;
    this.wake = wake;
    this.quality = quality;
    this.caffeine = caffeine;
    this.exercise = exercise;
  }

  duration() {
    return normDuration(this.bed, this.wake);
  }
}

function copyLog(log) {
  return new Log(log.lid, log.date, log.bed, log.wake, log.quality, log.caffeine, log.exercise);
}

class Action {
  constructor(kind, lid, field, snap) {
    this.kind = kind;
    this.lid = lid;
    this.field = field === undefined ? 0 : field;
    this.snap = snap === undefined ? null : snap;
  }
}

class User {
  constructor(uid, name, target, chrono) {
    this.uid = uid;
    this.name = name;
    this.target = target;
    this.chrono = chrono;
    this.logs = [];
    this.hist = [];
  }

  indexOf(lid) {
    let index = 0;
    while (index < this.logs.length) {
      if (this.logs[index].lid === lid) {
        return index;
      }
      index += 1;
    }
    return -1;
  }

  findLog(lid) {
    const index = this.indexOf(lid);
    if (index < 0) {
      return null;
    }
    return this.logs[index];
  }
}

class World {
  constructor() {
    this.users = new Map();
  }

  findUser(uid) {
    if (!this.users.has(uid)) {
      return null;
    }
    return this.users.get(uid);
  }

  register(uid, name, target, chrono) {
    const user = new User(uid, name, target, chrono);
    this.users.set(uid, user);
    return user;
  }
}

function readField(log, field) {
  if (field === 1) {
    return log.bed;
  }
  if (field === 2) {
    return log.wake;
  }
  if (field === 3) {
    return log.quality;
  }
  if (field === 4) {
    return log.caffeine;
  }
  if (field === 5) {
    return log.exercise;
  }
  return -1;
}

function writeField(log, field, value) {
  if (field === 1) {
    log.bed = value;
  } else if (field === 2) {
    log.wake = value;
  } else if (field === 3) {
    log.quality = value;
  } else if (field === 4) {
    log.caffeine = value;
  } else if (field === 5) {
    log.exercise = value;
  } else if (field === 6) {
    log.date = value;
  }
}

function dateOrdinal(date) {
  let year = parseInt(date.slice(0, 4), 10);
  const month = parseInt(date.slice(5, 7), 10);
  const day = parseInt(date.slice(8, 10), 10);
  if (month <= 2) {
    year -= 1;
  }
  const era = Math.floor(year / 400);
  const yoe = year - era * 400;
  const shifted = month > 2 ? month - 3 : month + 9;
  const doy = Math.floor((153 * shifted + 2) / 5) + day - 1;
  const doe = yoe * 365 + Math.floor(yoe / 4) - Math.floor(yoe / 100) + doy;
  return era * 146097 + doe - 719468;
}

function maxStreak(user) {
  const days = [];
  for (const log of user.logs) {
    if (log.quality >= 60) {
      days.push(dateOrdinal(log.date));
    }
  }
  days.sort((a, b) => a - b);
  let best = 0;
  let run = 0;
  let prev = null;
  for (const day of days) {
    if (prev !== null && day === prev) {
      continue;
    }
    if (prev !== null && day === prev + 1) {
      run += 1;
    } else {
      run = 1;
    }
    prev = day;
    if (run > best) {
      best = run;
    }
  }
  return best;
}

module.exports = {
  MAX_LOGS,
  MAX_HIST,
  MIN_DURATION,
  MAX_DURATION,
  Log,
  Action,
  User,
  World,
  clamp,
  normDuration,
  chronoIdeal,
  copyLog,
  readField,
  writeField,
  dateOrdinal,
  maxStreak,
};
