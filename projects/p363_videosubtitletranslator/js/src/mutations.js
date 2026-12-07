'use strict';

const { fail, parseText, parseUint, validId, validLang } = require('./parser');
const { record } = require('./history');
const { cueScore } = require('./ranking');
const {
  MAX_CUES,
  MAX_TRANS,
  getProject,
  createProjectEntry,
  addCue: addCueToProject,
  findCue,
  removeCue
} = require('./store');

function newProject(store, tokens) {
  if (tokens.length !== 5) {
    return [fail('SYNTAX')];
  }
  const pid = tokens[1];
  const src = tokens[2];
  const dst = tokens[3];
  if (!validId(pid) || !validLang(src) || !validLang(dst)) {
    return [fail('ARG')];
  }
  const [code, duration] = parseUint(tokens[4], 1, 1000000000);
  if (code !== null) {
    return [fail(code)];
  }
  if (src === dst) {
    return [fail('LANG')];
  }
  if (getProject(store, pid) !== undefined) {
    return [fail('EXISTS')];
  }
  const [project, err] = createProjectEntry(store, pid, src, dst, duration);
  if (err !== null) {
    return [fail(err)];
  }
  return ['OK NEW ' + project.pid];
}

function addCue(store, tokens) {
  if (tokens.length < 5) {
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
  const [startCode, start] = parseUint(tokens[2], 0, project.duration - 1);
  if (startCode !== null) {
    return [fail(startCode)];
  }
  const [endCode, end] = parseUint(tokens[3], 1, project.duration);
  if (endCode !== null) {
    return [fail(endCode)];
  }
  if (start >= end) {
    return [fail('RANGE')];
  }
  const text = parseText(tokens, 4);
  if (text === null) {
    return [fail('TEXT')];
  }
  if (project.cues.length >= MAX_CUES) {
    return [fail('CAPACITY')];
  }
  record(project);
  const cue = addCueToProject(project, start, end, text);
  return ['OK CUE ' + cue.idx + ' ' + cue.start + ' ' + cue.end];
}

function setTranslation(store, tokens) {
  if (tokens.length < 5) {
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
  const [code, idx] = parseUint(tokens[2], 1, 2147483647);
  if (code !== null) {
    return [fail(code)];
  }
  const lang = tokens[3];
  if (!validLang(lang)) {
    return [fail('LANG')];
  }
  const text = parseText(tokens, 4);
  if (text === null) {
    return [fail('TEXT')];
  }
  const cue = findCue(project, idx);
  if (cue === undefined) {
    return [fail('NO_CUE')];
  }
  if (!cue.tr.has(lang) && cue.tr.size >= MAX_TRANS) {
    return [fail('CAPACITY')];
  }
  record(project);
  cue.tr.set(lang, text);
  return ['OK TR ' + idx + ' ' + lang + ' ' + cueScore(cue, lang)];
}

function deleteCue(store, tokens) {
  if (tokens.length !== 3) {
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
  const [code, idx] = parseUint(tokens[2], 1, 2147483647);
  if (code !== null) {
    return [fail(code)];
  }
  const cue = findCue(project, idx);
  if (cue === undefined) {
    return [fail('NO_CUE')];
  }
  record(project);
  removeCue(project, cue);
  return ['OK DEL ' + idx];
}

module.exports = {
  newProject,
  addCue,
  setTranslation,
  deleteCue
};
