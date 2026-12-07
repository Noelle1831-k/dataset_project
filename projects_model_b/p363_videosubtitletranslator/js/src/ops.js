'use strict';

const dom = require('./domain');
const lexer = require('./lexer');

const CREATE_KEYS = ['id', 'video', 'src', 'dst', 'fmt', 'cues', 'chars'];

function createEngine(registry, journal) {
  function create(fields) {
    lexer.hasOnly(fields, CREATE_KEYS);
    lexer.requireFields(fields, CREATE_KEYS);
    const pid = lexer.parseWord(fields.id);
    const video = lexer.parseWord(fields.video, 1, 32);
    const src = lexer.parseEnum(fields.src, dom.LANGS);
    const dst = lexer.parseEnum(fields.dst, dom.LANGS);
    const fmt = lexer.parseEnum(fields.fmt, dom.FORMATS);
    if (src === dst) throw new lexer.LexError('ARG');
    const cues = lexer.parseIntField(fields.cues, 1, dom.MAX_CUES);
    const chars = lexer.parseIntField(fields.chars, 0, dom.MAX_CHARS);
    const project = dom.buildProject(pid, video, src, dst, fmt, cues, chars);
    if (!registry.add(project)) throw new lexer.LexError('DUP');
    journal.recordCreate(pid);
    return [`OK id=${pid} cost=${project.cost} status=${dom.OPEN}`];
  }

  function translate(fields) {
    lexer.hasOnly(fields, ['id', 'segs']);
    lexer.requireFields(fields, ['id', 'segs']);
    const pid = lexer.parseWord(fields.id);
    const project = registry.get(pid);
    if (project === undefined) throw new lexer.LexError('NOTFOUND');
    if (project.status === dom.LOCKED) throw new lexer.LexError('STATE');
    const segs = lexer.parseIntField(fields.segs, 0, project.cues);
    const snap = dom.snapshot(project);
    project.segs = segs;
    project.coverage = dom.coverageBps(segs, project.cues);
    project.status = dom.classify(segs, project.cues);
    journal.recordMutation(pid, snap);
    let line = `OK id=${pid} status=${project.status} coverage=${project.coverage} segs=${segs}`;
    if (project.coverage < dom.LOW_COVERAGE) line += ' alert=LOW';
    return [line];
  }

  function revise(fields) {
    lexer.hasOnly(fields, ['id', 'cues', 'chars', 'fmt']);
    lexer.requireFields(fields, ['id', 'cues', 'chars']);
    const pid = lexer.parseWord(fields.id);
    const project = registry.get(pid);
    if (project === undefined) throw new lexer.LexError('NOTFOUND');
    if (project.status === dom.LOCKED) throw new lexer.LexError('STATE');
    const cues = lexer.parseIntField(fields.cues, 1, dom.MAX_CUES);
    const chars = lexer.parseIntField(fields.chars, 0, dom.MAX_CHARS);
    const fmt = fields.fmt === undefined
      ? project.fmt : lexer.parseEnum(fields.fmt, dom.FORMATS);
    if (!dom.checkFootprint(cues, chars)) throw new lexer.LexError('RANGE');
    const snap = dom.snapshot(project);
    project.cues = cues;
    project.chars = chars;
    project.fmt = fmt;
    project.segs = 0;
    project.coverage = 0;
    project.status = dom.OPEN;
    project.rev += 1;
    dom.refreshCost(project);
    journal.recordMutation(pid, snap);
    return [`OK id=${pid} cost=${project.cost} rev=${project.rev} status=${project.status}`];
  }

  function lock(fields) {
    lexer.hasOnly(fields, ['id']);
    lexer.requireFields(fields, ['id']);
    const pid = lexer.parseWord(fields.id);
    const project = registry.get(pid);
    if (project === undefined) throw new lexer.LexError('NOTFOUND');
    if (project.status !== dom.LOCKED) {
      const snap = dom.snapshot(project);
      project.status = dom.LOCKED;
      journal.recordMutation(pid, snap);
    }
    return [`OK id=${pid} status=${project.status}`];
  }

  function rollback(fields) {
    lexer.hasOnly(fields, ['n']);
    lexer.requireFields(fields, ['n']);
    const n = lexer.parseIntField(fields.n, 1, 1000);
    if (n > journal.size()) throw new lexer.LexError('RANGE');
    journal.undo(registry, n, dom.restore);
    return [`OK rolled=${n} size=${journal.size()}`];
  }

  return { registry, journal, create, translate, revise, lock, rollback };
}

module.exports = { createEngine, CREATE_KEYS };
