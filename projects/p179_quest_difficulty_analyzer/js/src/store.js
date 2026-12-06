"use strict";

const { inParamRange } = require("./parser");
const MAX_QUESTS = 256;

class Quest {
  constructor(qid, enemy, skill, time) {
    this.qid = qid;
    this.enemy = enemy;
    this.skill = skill;
    this.time = time;
  }

  clone() {
    return new Quest(this.qid, this.enemy, this.skill, this.time);
  }
}

function questScore(quest) {
  let pressure = 300 - quest.time;
  if (pressure < 0) {
    pressure = 0;
  }
  return quest.enemy * 4 + quest.skill * 3 + pressure;
}

function questGrade(score) {
  if (score >= 850) {
    return "S";
  } else if (score >= 700) {
    return "A";
  } else if (score >= 550) {
    return "B";
  } else if (score >= 400) {
    return "C";
  }
  return "D";
}

function validValues(enemy, skill, time) {
  return inParamRange(enemy, skill, time);
}

class Roster {
  constructor() {
    this.items = new Map();
  }

  size() {
    return this.items.size;
  }

  full() {
    return this.items.size >= MAX_QUESTS;
  }

  find(qid) {
    return this.items.get(qid);
  }

  insert(quest) {
    this.items.set(quest.qid, quest);
  }

  erase(qid) {
    this.items.delete(qid);
  }

  snapshot() {
    const rows = Array.from(this.items.values());
    rows.sort((left, right) => left.qid < right.qid ? -1 : left.qid > right.qid ? 1 : 0);
    return rows;
  }
}

module.exports = { MAX_QUESTS, Quest, Roster, questScore, questGrade, validValues };
