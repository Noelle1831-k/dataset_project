"use strict";

const POSITIVE = new Set(
  ("love light sun gold heart dream free fire rise home sing grace hope warm " +
    "bright sweet shine alive young true").split(" ")
);
const NEGATIVE = new Set(
  ("cold dark rain pain tear lost dead fear break alone shadow fall scream hate " +
    "grey empty ghost blade burn torn").split(" ")
);

function wordCounts(song) {
  const counts = new Map();
  for (const line of song.lines) {
    for (const word of line) {
      const seen = counts.get(word);
      if (seen === undefined) {
        counts.set(word, 1);
      } else {
        counts.set(word, seen + 1);
      }
    }
  }
  return counts;
}

function letterCount(word) {
  let total = 0;
  for (const ch of word) {
    if (ch >= "a" && ch <= "z") {
      total += 1;
    }
  }
  return total;
}

function sentiment(song) {
  let score = 0;
  for (const word of song.flatWords()) {
    if (POSITIVE.has(word)) {
      score += 2;
    } else if (NEGATIVE.has(word)) {
      score -= 2;
    }
  }
  return score;
}

function theme(song) {
  let pos = 0;
  let neg = 0;
  for (const word of song.flatWords()) {
    if (POSITIVE.has(word)) {
      pos += 1;
    } else if (NEGATIVE.has(word)) {
      neg += 1;
    }
  }
  if (pos > neg) {
    return "HOPE";
  }
  if (neg > pos) {
    return "MELANCHOLY";
  }
  return pos > 0 ? "BALANCE" : "NEUTRAL";
}

function rhymeKey(word) {
  let letters = "";
  for (const ch of word) {
    if (ch >= "a" && ch <= "z") {
      letters += ch;
    }
  }
  if (letters.length >= 2) {
    return letters.slice(letters.length - 2);
  }
  return letters;
}

function rhymeScheme(song) {
  const labels = new Map();
  let nextCode = 0;
  let scheme = "";
  for (const line of song.lines) {
    if (line.length === 0) {
      continue;
    }
    const key = rhymeKey(line[line.length - 1]);
    if (!labels.has(key)) {
      labels.set(key, String.fromCharCode(65 + (nextCode % 26)));
      nextCode += 1;
    }
    scheme += labels.get(key);
    if (scheme.length >= 24) {
      break;
    }
  }
  return scheme;
}

function longestWord(song) {
  let best = "";
  let bestLen = -1;
  for (const word of song.flatWords()) {
    const size = letterCount(word);
    if (size > bestLen || (size === bestLen && (best === "" || word < best))) {
      best = word;
      bestLen = size;
    }
  }
  return best;
}

function topWords(song, limit) {
  const pairs = [];
  for (const entry of wordCounts(song).entries()) {
    pairs.push([entry[0], entry[1]]);
  }
  pairs.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    return left[0] > right[0] ? 1 : 0;
  });
  if (limit < pairs.length) {
    return pairs.slice(0, limit);
  }
  return pairs;
}

function statsLine(song) {
  const words = song.words();
  const uniq = wordCounts(song).size;
  const letters = song.letters();
  let avg = 0;
  if (words > 0) {
    avg = Math.floor((letters * 100) / words);
  }
  const tops = topWords(song, 1);
  const top = tops.length > 0 ? tops[0][0] : "-";
  return "STAT " + song.sid + " words=" + words + " lines=" + song.lines.length +
    " uniq=" + uniq + " avg=" + avg + " longest=" + longestWord(song) +
    " top=" + top + " sent=" + sentiment(song) + " theme=" + theme(song) +
    " rhyme=" + rhymeScheme(song);
}

module.exports = {
  POSITIVE,
  NEGATIVE,
  wordCounts,
  letterCount,
  sentiment,
  theme,
  rhymeKey,
  rhymeScheme,
  longestWord,
  topWords,
  statsLine,
};
