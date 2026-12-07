'use strict';

const { fail, parseUint, validId, validLang } = require('./parser');
const { cueScore, rankCues } = require('./ranking');
const { getProject, translation } = require('./store');

function view(store, tokens) {
  if (tokens.length !== 6) {
    return [fail('SYNTAX')];
  }
  const pid = tokens[1];
  if (!validId(pid)) {
    return [fail('ARG')];
  }
  const project = getProject(store, pid);
  if (project === undefined) {
    return [fail('NO_PROJECT')];
  }
  const lang = tokens[2];
  if (!validLang(lang)) {
    return [fail('LANG')];
  }
  const [startCode, start] = parseUint(tokens[3], 0, 1000000000);
  if (startCode !== null) {
    return [fail(startCode)];
  }
  const [endCode, end] = parseUint(tokens[4], 0, 1000000000);
  if (endCode !== null) {
    return [fail(endCode)];
  }
  if (start >= end) {
    return [fail('RANGE')];
  }
  const [limitCode, limit] = parseUint(tokens[5], 1, 20);
  if (limitCode !== null) {
    return [fail(limitCode)];
  }
  const matched = project.cues.filter(
    (cue) => cue.start < end && cue.end > start
  );
  const chosen = rankCues(matched, lang, limit);
  const lines = ['VIEW ' + matched.length + ' ' + chosen.length];
  for (const cue of chosen) {
    const stored = translation(cue, lang);
    const display = stored === undefined ? cue.text : stored;
    lines.push(
      'ROW ' + cue.idx + ' ' + cue.start + ' ' + cue.end + ' ' +
      cueScore(cue, lang) + ' ' + display
    );
  }
  return lines;
}

module.exports = {
  view
};
