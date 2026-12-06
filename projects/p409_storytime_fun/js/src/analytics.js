"use strict";

const { scene_words, quiz_points, total_words } = require("./query");
const { readiness } = require("./ranking");


function word_median(words) {
  const count = words.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return words[Math.floor(count / 2)];
  }
  const left = words[count / 2 - 1];
  const right = words[count / 2];
  return Math.floor((left + right) / 2);
}


function stats_line(story) {
  const words = scene_words(story).slice().sort((a, b) => a - b);
  const count = words.length;
  const total = total_words(story);
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = word_median(words);
  const low = count > 0 ? words[0] : 0;
  const high = count > 0 ? words[count - 1] : 0;
  const quiz = quiz_points(story);
  const score = readiness(story);
  return "STATS " + story.id + " " + String(count) + " " + String(total) + " " + String(mean) + " " +
    String(median) + " " + String(low) + " " + String(high) + " " + String(quiz) + " " + String(score);
}

module.exports = { word_median, stats_line };
