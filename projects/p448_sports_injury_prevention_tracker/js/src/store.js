"use strict";

// Entity containers, sport indexes and fixed capacity limits.
const MAX_EXERCISES = 128;
const MAX_HISTORY = 200;

class Athlete {
  constructor(aid, name, sport, age, level) {
    this.aid = aid;
    this.name = name;
    this.sport = sport;
    this.age = age;
    this.level = level;
    this.planSecs = 0;
    this.planValue = 0;
  }
}

class Exercise {
  constructor(eid, name, sport, secs, load) {
    this.eid = eid;
    this.name = name;
    this.sport = sport;
    this.secs = secs;
    this.load = load;
  }
}

class Injury {
  constructor(iid, aid, kind, severity, days) {
    this.iid = iid;
    this.aid = aid;
    this.kind = kind;
    this.severity = severity;
    this.days = days;
    this.recovery = 0;
  }
}

class Store {
  constructor() {
    this.athletes = new Map();
    this.exercises = new Map();
    this.injuries = new Map();
  }

  athleteCount() {
    return this.athletes.size;
  }

  exerciseCount() {
    return this.exercises.size;
  }

  injuryCount() {
    return this.injuries.size;
  }

  getAthlete(aid) {
    return this.athletes.get(aid);
  }

  getExercise(eid) {
    return this.exercises.get(eid);
  }

  getInjury(iid) {
    return this.injuries.get(iid);
  }

  addAthlete(athlete) {
    if (this.athletes.has(athlete.aid)) {
      return false;
    }
    this.athletes.set(athlete.aid, athlete);
    return true;
  }

  addExercise(exercise) {
    if (this.exercises.has(exercise.eid) || this.exercises.size >= MAX_EXERCISES) {
      return false;
    }
    this.exercises.set(exercise.eid, exercise);
    return true;
  }

  addInjury(injury) {
    if (this.injuries.has(injury.iid)) {
      return false;
    }
    this.injuries.set(injury.iid, injury);
    return true;
  }

  removeAthlete(aid) {
    this.athletes.delete(aid);
  }

  removeExercise(eid) {
    this.exercises.delete(eid);
  }

  removeInjury(iid) {
    this.injuries.delete(iid);
  }

  injuriesOf(aid) {
    const selected = [];
    for (const injury of this.injuries.values()) {
      if (injury.aid === aid) {
        selected.push(injury);
      }
    }
    selected.sort((left, right) => compareIds(left.iid, right.iid));
    return selected;
  }

  athletesOf(sport) {
    const selected = [];
    for (const athlete of this.athletes.values()) {
      if (athlete.sport === sport) {
        selected.push(athlete);
      }
    }
    selected.sort((left, right) => compareIds(left.aid, right.aid));
    return selected;
  }

  exercisesOf(sport) {
    const selected = [];
    for (const exercise of this.exercises.values()) {
      if (exercise.sport === sport) {
        selected.push(exercise);
      }
    }
    selected.sort((left, right) => compareIds(left.eid, right.eid));
    return selected;
  }
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

module.exports = { MAX_EXERCISES, MAX_HISTORY, Athlete, Exercise, Injury, Store, compareIds };
