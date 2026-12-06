"use strict";

function medianDuration(durations) {
  if (durations.length === 0) {
    return 0;
  }
  const values = durations.slice().sort((left, right) => left - right);
  const size = values.length;
  if (size % 2 === 1) {
    return values[Math.floor(size / 2)];
  }
  const lower = values[size / 2 - 1];
  const upper = values[size / 2];
  return Math.floor((lower + upper) / 2);
}

function topGenre(songs) {
  const counts = {};
  for (const song of songs) {
    if (Object.hasOwn(counts, song.genre)) {
      counts[song.genre] += 1;
    } else {
      counts[song.genre] = 1;
    }
  }
  const names = Object.keys(counts).sort();
  let best = "-";
  let bestCount = 0;
  for (const name of names) {
    if (counts[name] > bestCount) {
      bestCount = counts[name];
      best = name;
    }
  }
  return best;
}

function cmdStats(store, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const songs = Array.from(store.songs.values());
  let totalEnergy = 0;
  const durations = [];
  for (const song of songs) {
    totalEnergy += song.energy;
    durations.push(song.dur);
  }
  let meanEnergy = 0;
  if (songs.length > 0) {
    meanEnergy = Math.floor(totalEnergy / songs.length);
  }
  const median = medianDuration(durations);
  const genre = topGenre(songs);
  return (
    "STATS songs=" +
    store.songs.size +
    " playlists=" +
    store.playlists.size +
    " mean_energy=" +
    meanEnergy +
    " median_dur=" +
    median +
    " top_genre=" +
    genre
  );
}

module.exports = { medianDuration, topGenre, cmdStats };
