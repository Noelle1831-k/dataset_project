"use strict";

class Record {
  constructor(id, date, steps, sleep, calories, stress) {
    this.id = id;
    this.date = date;
    this.steps = steps;
    this.sleep = sleep;
    this.calories = calories;
    this.stress = stress;
  }

  score() {
    const stepPoints = Math.min(this.steps, 10000) * 30 / 10000;
    let sleepPoints;
    if (this.sleep <= 480) {
      sleepPoints = Math.floor(this.sleep * 30 / 480);
    } else {
      sleepPoints = 30 - Math.floor((this.sleep - 480) * 30 / 480);
      if (sleepPoints < 0) {
        sleepPoints = 0;
      }
    }
    let caloriePoints;
    if (this.calories <= 2000) {
      caloriePoints = Math.floor(this.calories * 20 / 2000);
    } else {
      caloriePoints = 20 - Math.floor((this.calories - 2000) * 20 / 2000);
      if (caloriePoints < 0) {
        caloriePoints = 0;
      }
    }
    const stressPoints = Math.floor((10 - this.stress) * 20 / 9);
    return Math.floor(stepPoints) + sleepPoints + caloriePoints + stressPoints;
  }

  copy() {
    return new Record(this.id, this.date, this.steps, this.sleep,
      this.calories, this.stress);
  }
}

class State {
  constructor() {
    this.records = new Map();
    this.history = [];
  }

  get(id) {
    return this.records.get(id);
  }

  contains(id) {
    return this.records.has(id);
  }

  put(record) {
    this.records.set(record.id, record);
  }

  remove(id) {
    return this.records.delete(id);
  }

  count() {
    return this.records.size;
  }

  allRecords() {
    return Array.from(this.records.values());
  }
}

module.exports = { Record, State };
