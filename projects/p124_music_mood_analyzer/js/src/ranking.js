"use strict";

function better(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  return left.trackId < right.trackId;
}

function insertionSort(tracks) {
  const ordered = tracks.slice();
  let index = 1;
  while (index < ordered.length) {
    const current = ordered[index];
    let cursor = index - 1;
    while (cursor >= 0 && better(current, ordered[cursor])) {
      ordered[cursor + 1] = ordered[cursor];
      cursor -= 1;
    }
    ordered[cursor + 1] = current;
    index += 1;
  }
  return ordered;
}

function rankTracks(tracks, k) {
  const ordered = insertionSort(tracks);
  let limit = k;
  if (limit > ordered.length) {
    limit = ordered.length;
  }
  const rows = [];
  let position = 1;
  while (position <= limit) {
    const track = ordered[position - 1];
    rows.push(String(position) + " " + track.trackId + " " + String(track.score));
    position += 1;
  }
  return { rows, actual: limit };
}

function formatRank(rows, actual) {
  const lines = ["OK RANK " + String(actual)];
  for (const row of rows) {
    lines.push(row);
  }
  return lines;
}

function percentileBucket(score, maximum) {
  if (maximum <= 0) {
    return 0;
  }
  return Math.floor((score * 100) / maximum);
}

function moodMix(ranked) {
  if (ranked.length === 0) {
    return "-";
  }
  return ranked[0].mood;
}

module.exports = {
  better, insertionSort, rankTracks, formatRank, percentileBucket, moodMix,
};
