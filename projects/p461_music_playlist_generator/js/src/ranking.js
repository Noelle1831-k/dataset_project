"use strict";

function songScore(song) {
  return song.energy * 3 + song.pop * 2 + Math.floor(song.dur / 60);
}

function outranks(left, right) {
  const leftScore = songScore(left);
  const rightScore = songScore(right);
  if (leftScore !== rightScore) {
    return leftScore > rightScore;
  }
  if (left.pop !== right.pop) {
    return left.pop > right.pop;
  }
  return left.id < right.id;
}

function matches(song, mood, genre) {
  if (mood !== "any" && song.mood !== mood) {
    return false;
  }
  if (genre !== "any" && song.genre !== genre) {
    return false;
  }
  return true;
}

function rankSongs(songs, mood, genre) {
  const pool = [];
  for (const song of songs) {
    if (matches(song, mood, genre)) {
      pool.push(song);
    }
  }
  let index = 1;
  while (index < pool.length) {
    const current = pool[index];
    let probe = index - 1;
    while (probe >= 0 && outranks(current, pool[probe])) {
      pool[probe + 1] = pool[probe];
      probe -= 1;
    }
    pool[probe + 1] = current;
    index += 1;
  }
  return pool;
}

module.exports = { songScore, outranks, matches, rankSongs };
