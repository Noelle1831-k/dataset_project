"use strict";

const { songWords } = require("./domain");

const POSITIVE = new Set(["love", "hope", "light", "dream", "smile", "joy", "free", "rise",
  "shine", "good", "peace", "sun", "warm", "home"]);
const NEGATIVE = new Set(["rain", "pain", "cry", "dark", "lost", "fear", "break", "cold",
  "alone", "hate", "fall", "tears", "shadow", "storm"]);

function rhymeKey(word) {
  return word.length >= 2 ? word.slice(-2) : word;
}

function calculateSong(song) {
  const words = songWords(song);
  const total = words.length;
  const unique = new Set(words).size;
  let chars = 0;
  for (const word of words) {
    chars += word.length;
  }
  let positive = 0;
  let negative = 0;
  for (const word of words) {
    if (POSITIVE.has(word)) {
      positive += 1;
    } else if (NEGATIVE.has(word)) {
      negative += 1;
    }
  }
  const difference = Math.abs(positive - negative);
  let direction = 0;
  if (positive > negative) {
    direction = 1;
  } else if (negative > positive) {
    direction = -1;
  }
  let adjustment = Math.floor(difference * 100 / total);
  if (adjustment > 50) {
    adjustment = 50;
  }
  const tone = 50 + direction * adjustment;
  let matches = 0;
  for (let index = 1; index < song.lines.length; index += 1) {
    if (rhymeKey(song.lines[index - 1][song.lines[index - 1].length - 1]) ===
        rhymeKey(song.lines[index][song.lines[index].length - 1])) {
      matches += 1;
    }
  }
  const rhyme = Math.floor(matches * 10000 / Math.max(1, song.lines.length - 1));
  const uniqueBp = Math.floor(unique * 10000 / total);
  const repeat = Math.floor((total - unique) * 10000 / total);
  const closeness = 100 - Math.abs(tone - 50) * 2;
  const score = Math.floor((uniqueBp * 30 + rhyme * 20 + closeness * 20 + repeat * 30) / 100);
  return { lines: song.lines.length, words: total, unique, avg_len: Math.floor(chars / total),
    tone, rhyme, repeat, score };
}

function metricValue(stats, name) {
  return stats[name];
}

function renderAnalysis(song, stats) {
  const statLine = "STATS lines=" + stats.lines + " words=" + stats.words + " unique=" + stats.unique +
    " avg_len=" + stats.avg_len + " tone=" + stats.tone + " rhyme=" + stats.rhyme +
    " repeat=" + stats.repeat + " score=" + stats.score;
  return ["OK ANALYZE id=" + song.sid, statLine];
}

function renderSong(song) {
  return "SONG id=" + song.sid + " title=" + song.title + " genre=" + song.genre +
    " theme=" + song.theme + " words=" + songWords(song).length;
}

module.exports = { calculateSong, metricValue, renderAnalysis, renderSong };
