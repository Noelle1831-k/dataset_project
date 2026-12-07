const { modeName, rootName } = require("./parser");

function trackLine(track) {
  return [
    "TRACK",
    track.id,
    rootName(track.root),
    modeName(track.mode),
    track.tempo,
    track.level,
    track.noteCount(),
    track.harmonyCount(),
    track.score,
  ].join(" ");
}

function byId(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function allTracks(store) {
  const ordered = store.tracks.slice().sort(byId);
  const lines = ordered.map(trackLine);
  lines.push("TOTAL " + ordered.length);
  return lines;
}

function filterTracks(store, minimum) {
  const selected = [];
  for (let index = 0; index < store.tracks.length; index += 1) {
    if (store.tracks[index].level >= minimum) {
      selected.push(store.tracks[index]);
    }
  }
  selected.sort(byId);
  const lines = selected.map(trackLine);
  lines.push("TOTAL " + selected.length);
  return lines;
}

function showTrack(store, trackId) {
  const track = store.find(trackId);
  if (track === undefined) {
    return null;
  }
  return [
    trackLine(track),
    "NOTES " + track.noteSummary(),
    "HARMONY " + track.harmonySummary(),
    "END",
  ];
}

module.exports = { trackLine, allTracks, filterTracks, showTrack };
