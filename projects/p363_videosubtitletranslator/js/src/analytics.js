'use strict';

const { fail, validId } = require('./parser');
const { bestCue } = require('./ranking');
const { getProject, translation } = require('./store');

function countWords(text) {
  return text.split(/\s+/).filter((part) => part.length > 0).length;
}

function stats(store, tokens) {
  if (tokens.length !== 2) {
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
  const count = project.cues.length;
  if (count === 0) {
    return ['STATS 0 0 0 0 0 0 0 0'];
  }
  const durations = project.cues
    .map((cue) => cue.end - cue.start)
    .sort((left, right) => left - right);
  const translated = project.cues.filter(
    (cue) => translation(cue, project.dst) !== undefined
  ).length;
  const coverage = Math.floor(translated * 10000 / count);
  const totalDuration = durations.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(totalDuration / count);
  const median = durations[Math.floor((count - 1) / 2)];
  const words = project.cues.reduce(
    (sum, cue) => sum + countWords(cue.text), 0
  );
  const [best, score] = bestCue(project, project.dst);
  const bestIdx = best === null ? 0 : best.idx;
  return [
    'STATS ' + count + ' ' + translated + ' ' + coverage + ' ' +
    mean + ' ' + median + ' ' + words + ' ' + bestIdx + ' ' + score
  ];
}

module.exports = {
  countWords,
  stats
};
