"use strict";

function collect(song) {
  const counts = new Map();
  for (let lineIndex = 0; lineIndex < song.lines.length; lineIndex += 1) {
    const words = song.lines[lineIndex].split(" ");
    for (let wordIndex = 0; wordIndex < words.length; wordIndex += 1) {
      const word = words[wordIndex];
      counts.set(word, (counts.get(word) || 0) + 1);
    }
  }
  return counts;
}

function totalWords(song) {
  let total = 0;
  for (let index = 0; index < song.lines.length; index += 1) {
    total += song.lines[index].split(" ").length;
  }
  return total;
}

function orderedPairs(song) {
  const pairs = Array.from(collect(song).entries());
  pairs.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    if (left[0] < right[0]) {
      return -1;
    }
    return left[0] > right[0] ? 1 : 0;
  });
  return pairs;
}

function topWords(song, limit) {
  if (limit < 0) {
    limit = 0;
  }
  return orderedPairs(song).slice(0, limit);
}

module.exports = { collect, totalWords, orderedPairs, topWords };
