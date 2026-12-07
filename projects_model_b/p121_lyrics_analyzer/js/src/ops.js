'use strict';

const lexer = require('./lexer');
const dom = require('./domain');
const metrics = require('./metrics');

function createEngine(registry, journal) {
  function record() {
    journal.record(registry);
  }

  function register(rest) {
    let pairs;
    try {
      pairs = lexer.splitPairs(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    const required = ['id', 'title', 'genre', 'bpm'];
    for (let index = 0; index < required.length; index += 1) {
      if (!(required[index] in pairs)) {
        return ['ERR MISSING_ARG'];
      }
    }
    const sid = pairs.id;
    const title = pairs.title;
    const genre = pairs.genre.toLowerCase();
    if (!dom.isValidId(sid)) {
      return ['ERR BAD_ID'];
    }
    if (!dom.isValidTitle(title)) {
      return ['ERR BAD_TITLE'];
    }
    if (!dom.isValidGenre(genre)) {
      return ['ERR BAD_GENRE'];
    }
    let bpm;
    try {
      bpm = lexer.parseInteger(pairs.bpm);
    } catch (err) {
      return ['ERR BAD_BPM'];
    }
    if (!dom.isValidBpm(bpm)) {
      return ['ERR BAD_BPM'];
    }
    if (registry.get(sid) !== undefined) {
      return ['ERR DUP_ID'];
    }
    record();
    registry.add(dom.createSong(sid, title, genre, bpm));
    return ['OK REGISTERED ' + sid];
  }

  function addLine(rest) {
    let head;
    try {
      head = lexer.takePair(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    if (head.key !== 'id') {
      return ['ERR BAD_ARG'];
    }
    if (!head.remainder.startsWith('text=')) {
      return ['ERR MISSING_ARG'];
    }
    const parsed = lexer.tokenizeWords(head.remainder.slice(5));
    if (parsed.tokens.length === 0) {
      return ['ERR BAD_TEXT'];
    }
    const song = registry.get(head.value);
    if (song === undefined) {
      return ['ERR NOT_FOUND'];
    }
    record();
    dom.appendLine(song, parsed.tokens, parsed.letters);
    return ['OK LINE ' + song.sid + ' lines=' + song.lines + ' words=' + song.words];
  }

  function update(rest) {
    let pairs;
    try {
      pairs = lexer.splitPairs(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    const required = ['id', 'field', 'value'];
    for (let index = 0; index < required.length; index += 1) {
      if (!(required[index] in pairs)) {
        return ['ERR MISSING_ARG'];
      }
    }
    const sid = pairs.id;
    const field = pairs.field.toLowerCase();
    const value = pairs.value;
    if (dom.UPDATE_FIELDS.indexOf(field) < 0) {
      return ['ERR BAD_FIELD'];
    }
    if (field === 'title' && !dom.isValidTitle(value)) {
      return ['ERR BAD_TITLE'];
    }
    if (field === 'genre' && !dom.isValidGenre(value.toLowerCase())) {
      return ['ERR BAD_GENRE'];
    }
    let status = '';
    if (field === 'status') {
      status = value.toUpperCase();
      if (!dom.isValidStatus(status)) {
        return ['ERR BAD_STATUS'];
      }
    }
    let number = 0;
    if (field === 'bpm') {
      try {
        number = lexer.parseInteger(value);
      } catch (err) {
        return ['ERR BAD_BPM'];
      }
      if (!dom.isValidBpm(number)) {
        return ['ERR BAD_BPM'];
      }
    }
    const song = registry.get(sid);
    if (song === undefined) {
      return ['ERR NOT_FOUND'];
    }
    record();
    let applied = value;
    if (field === 'title') {
      song.title = value;
    } else if (field === 'genre') {
      song.genre = value.toLowerCase();
      applied = song.genre;
    } else if (field === 'status') {
      song.status = status;
      applied = status;
    } else {
      song.bpm = number;
      applied = String(number);
    }
    return ['OK UPDATED ' + sid + ' ' + field + '=' + applied];
  }

  function remove(rest) {
    let pairs;
    try {
      pairs = lexer.splitPairs(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    if (!('id' in pairs)) {
      return ['ERR MISSING_ARG'];
    }
    const sid = pairs.id;
    if (registry.get(sid) === undefined) {
      return ['ERR NOT_FOUND'];
    }
    record();
    registry.remove(sid);
    return ['OK REMOVED ' + sid];
  }

  function report(rest) {
    let pairs;
    try {
      pairs = lexer.splitPairs(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    if (!('id' in pairs)) {
      return ['ERR MISSING_ARG'];
    }
    const song = registry.get(pairs.id);
    if (song === undefined) {
      return ['ERR NOT_FOUND'];
    }
    return [metrics.renderReport(song)];
  }

  function rollback(rest) {
    let pairs;
    try {
      pairs = lexer.splitPairs(rest);
    } catch (err) {
      return ['ERR ' + err.message];
    }
    if (!('steps' in pairs)) {
      return ['ERR MISSING_ARG'];
    }
    let steps;
    try {
      steps = lexer.parseInteger(pairs.steps);
    } catch (err) {
      return ['ERR BAD_ARG'];
    }
    if (steps < 0) {
      return ['ERR BAD_ARG'];
    }
    if (steps > 0) {
      const state = journal.rollback(steps);
      if (state === null) {
        return ['ERR ROLLBACK_RANGE'];
      }
      registry.restore(state);
    }
    return ['OK ROLLBACK steps=' + steps + ' songs=' + registry.count()
      + ' journal=' + journal.depth()];
  }

  return { register, addLine, update, remove, report, rollback };
}

module.exports = { createEngine };
