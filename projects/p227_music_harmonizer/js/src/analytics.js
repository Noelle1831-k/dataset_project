function mean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function aggregate(store) {
  const tempos = [];
  const scores = [];
  const levels = [];
  let noteTotal = 0;
  let harmonyTotal = 0;
  for (let index = 0; index < store.tracks.length; index += 1) {
    const track = store.tracks[index];
    tempos.push(track.tempo);
    scores.push(track.score);
    levels.push(track.level);
    noteTotal += track.noteCount();
    harmonyTotal += track.harmonyCount();
  }
  return {
    tracks: store.tracks.length,
    notes: noteTotal,
    harmony: harmonyTotal,
    avgTempo: mean(tempos),
    medianTempo: median(tempos),
    avgLevel: mean(levels),
    maxScore: scores.length === 0 ? 0 : Math.max(...scores),
    minScore: scores.length === 0 ? 0 : Math.min(...scores),
  };
}

function statsLine(store) {
  const data = aggregate(store);
  const parts = [
    "STATS",
    "tracks=" + data.tracks,
    "notes=" + data.notes,
    "harmony=" + data.harmony,
    "avg_tempo=" + data.avgTempo,
    "median_tempo=" + data.medianTempo,
    "avg_level=" + data.avgLevel,
    "max_score=" + data.maxScore,
    "min_score=" + data.minScore,
  ];
  return parts.join(" ");
}

module.exports = { mean, median, aggregate, statsLine };
