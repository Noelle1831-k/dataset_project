"use strict";

function renderTrack(track) {
  return `TRACK id=${track.id} key=${track.key} style=${track.style} level=${track.level} ` +
    `score=${track.score} notes=${track.notes.length} harmony=${track.harmony.length}`;
}

function trackMean(track) {
  if (track.harmony.length === 0) return 0;
  return Math.floor(track.totalInterval / track.harmony.length);
}

function renderReport(track, version) {
  return `REPORT id=${track.id} key=${track.key} style=${track.style} level=${track.level} ` +
    `notes=${track.notes.length} harmony=${track.harmony.length} mean=${trackMean(track)} ` +
    `span=${track.span} tension=${track.tension} score=${track.score} version=${version}`;
}

function renderGlobal(registry, version) {
  const totals = registry.aggregate();
  if (totals.tracks === 0) {
    return `REPORT tracks=0 notes=0 harmony=0 mean=0 span=0 tension=0 score=0 top=- version=${version}`;
  }
  const mean = totals.harmony === 0 ? 0 : Math.floor(totals.totalInterval / totals.harmony);
  const span = totals.harmony === 0 ? 0 : totals.maxNote - totals.minNote;
  const average = Math.floor(totals.score / totals.tracks);
  const ordered = registry.allTracks().sort((left, right) => {
    if (left.score !== right.score) return right.score - left.score;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
  const top = ordered.length === 0 ? "-" : ordered[0].id;
  return `REPORT tracks=${totals.tracks} notes=${totals.notes} harmony=${totals.harmony} ` +
    `mean=${mean} span=${span} tension=${totals.tension} score=${average} top=${top} version=${version}`;
}

module.exports = { renderTrack, renderReport, renderGlobal, trackMean };
