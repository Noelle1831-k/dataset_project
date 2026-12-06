"use strict";

const ranking = require("./ranking");

const POSITIVE = new Set(["love", "joy", "hope", "light", "smile", "dream", "happy",
  "shine", "heart", "free", "strong", "rise", "sun", "gold", "sweet", "good"]);
const NEGATIVE = new Set(["cry", "pain", "fear", "hate", "dark", "lost", "lonely",
  "break", "tears", "cold", "fall", "sad", "hurt", "empty", "shadow", "death"]);

function medianLength(song) {
  const lengths = [];
  for (let index = 0; index < song.lines.length; index += 1) {
    lengths.push(song.lines[index].split(" ").length);
  }
  if (lengths.length === 0) {
    return 0;
  }
  lengths.sort((left, right) => left - right);
  const middle = Math.floor(lengths.length / 2);
  if (lengths.length % 2 === 1) {
    return lengths[middle];
  }
  return Math.floor((lengths[middle - 1] + lengths[middle]) / 2);
}

function scoreSentiment(song) {
  let score = 0;
  for (let index = 0; index < song.lines.length; index += 1) {
    const words = song.lines[index].split(" ");
    for (let wordIndex = 0; wordIndex < words.length; wordIndex += 1) {
      const word = words[wordIndex];
      if (POSITIVE.has(word)) {
        score += 1;
      } else if (NEGATIVE.has(word)) {
        score -= 1;
      }
    }
  }
  return score;
}

function schemeLabel(index) {
  if (index < 26) {
    return String.fromCharCode(65 + index);
  }
  if (index < 52) {
    return String.fromCharCode(97 + index - 26);
  }
  return "#";
}

function rhymeScheme(song) {
  const known = new Map();
  const labels = [];
  for (let index = 0; index < song.lines.length; index += 1) {
    const words = song.lines[index].split(" ");
    const last = words[words.length - 1];
    const key = last.length >= 2 ? last.slice(-2) : last;
    if (!known.has(key)) {
      known.set(key, known.size);
    }
    labels.push(schemeLabel(known.get(key)));
  }
  return labels.length === 0 ? "-" : labels.join("");
}

function buildReport(song, limit) {
  const count = song.lines.length;
  const total = ranking.totalWords(song);
  const unique = ranking.collect(song).size;
  const average = count === 0 ? 0 : Math.floor(total / count);
  const sentiment = scoreSentiment(song);
  let tone = "neutral";
  if (sentiment > 0) {
    tone = "positive";
  } else if (sentiment < 0) {
    tone = "negative";
  }
  const ranked = ranking.topWords(song, limit);
  let longest = 0;
  for (let index = 0; index < song.lines.length; index += 1) {
    const length = song.lines[index].split(" ").length;
    if (length > longest) {
      longest = length;
    }
  }
  const output = [
    "REPORT " + song.songId,
    "LINES " + String(count),
    "WORDS " + String(total),
    "UNIQUE " + String(unique),
    "AVG " + String(average),
    "MEDIAN " + String(medianLength(song)),
    "LONGEST " + String(longest),
    "SENTIMENT " + String(sentiment),
    "TONE " + tone,
    "RHYME " + rhymeScheme(song),
    "TOP " + String(ranked.length)
  ];
  for (let index = 0; index < ranked.length; index += 1) {
    const pair = ranked[index];
    output.push("WORD " + String(index + 1) + " " + pair[0] + " " + String(pair[1]));
  }
  output.push("END");
  return output;
}

module.exports = { medianLength, scoreSentiment, rhymeScheme, buildReport };
