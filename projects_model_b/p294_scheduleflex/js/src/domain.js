"use strict";

const STATUS = Object.freeze({
  SCHEDULED: "SCHEDULED",
  UNSCHEDULED: "UNSCHEDULED",
});

const LIMITS = Object.freeze({
  priorityMin: 0,
  priorityMax: 100,
  durationMin: 1,
  durationMax: 480,
  horizonEnd: 10080,
});

function makeTask(id, name, prio, dur, deadline, start = -1) {
  return {
    id,
    name,
    prio,
    dur,
    deadline,
    start,
    get end() {
      return this.start < 0 ? -1 : this.start + this.dur;
    },
    get scheduled() {
      return this.start >= 0;
    },
    get status() {
      return this.start >= 0 ? STATUS.SCHEDULED : STATUS.UNSCHEDULED;
    },
    clone() {
      return makeTask(this.id, this.name, this.prio, this.dur, this.deadline, this.start);
    },
    toRecord() {
      return [this.id, this.name, this.prio, this.dur, this.deadline, this.start];
    },
  };
}

function taskFromRecord(record) {
  return makeTask(record[0], record[1], record[2], record[3], record[4], record[5]);
}

function validValues(name, prio, dur, deadline) {
  return Boolean(name)
    && prio >= LIMITS.priorityMin && prio <= LIMITS.priorityMax
    && dur >= LIMITS.durationMin && dur <= LIMITS.durationMax
    && deadline >= 0 && deadline <= LIMITS.horizonEnd;
}

function validWindow(begin, end) {
  return begin >= 0 && begin < end && end <= LIMITS.horizonEnd;
}

function fitsWindow(start, dur, begin, end) {
  return start >= begin && start + dur <= end;
}

function overlaps(start, dur, otherStart, otherDur) {
  return start < otherStart + otherDur && otherStart < start + dur;
}

function intervalConflicts(start, dur, reservations) {
  return reservations.some(([otherStart, otherDur]) =>
    overlaps(start, dur, otherStart, otherDur));
}

module.exports = {
  STATUS, LIMITS, makeTask, taskFromRecord, validValues,
  validWindow, fitsWindow, overlaps, intervalConflicts,
};
