"use strict";

const { ERR_MISS } = require("./parser");
const { questScore, questGrade } = require("./store");

function rateQuest(roster, qid) {
  const quest = roster.find(qid);
  if (quest === undefined) {
    return ERR_MISS;
  }
  const score = questScore(quest);
  const grade = questGrade(score);
  return "RATE " + quest.qid + " " + score + " " + grade + " " +
    quest.enemy + " " + quest.skill + " " + quest.time;
}

function gradeMatches(quest, grade) {
  if (grade === "ALL") {
    return true;
  }
  return questGrade(questScore(quest)) === grade;
}

function filtered(roster, grade) {
  const result = [];
  const rows = roster.snapshot();
  for (let i = 0; i < rows.length; i += 1) {
    if (gradeMatches(rows[i], grade)) {
      result.push(rows[i]);
    }
  }
  return result;
}

module.exports = { rateQuest, gradeMatches, filtered };
