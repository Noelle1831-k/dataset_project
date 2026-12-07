"use strict";

const { buildTrack, applyEdits } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function failed(code) {
  return { ok: false, lines: [`ERR ${code}`] };
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal(registry);

  function commit() {
    return journal.record();
  }

  function load(id, key, style, level, notes) {
    if (registry.exists(id)) {
      return failed("EXISTS");
    }
    const track = buildTrack(id, key, style, level, notes);
    registry.add(track);
    const version = commit();
    return {
      ok: true,
      lines: [`OK LOAD id=${id} version=${version} score=${track.score} harmony=${track.harmony.length}`],
    };
  }

  function harmonize(id, level, style) {
    const track = registry.get(id);
    if (track === undefined) {
      return failed("NOT_FOUND");
    }
    const nextLevel = level === undefined ? track.level : level;
    const nextStyle = style === undefined ? track.style : style;
    const updated = applyEdits(track, track.key, nextStyle, nextLevel, track.notes);
    registry.add(updated);
    const version = commit();
    return {
      ok: true,
      lines: [`OK HARMONIZE id=${id} version=${version} score=${updated.score} harmony=${updated.harmony.length}`],
    };
  }

  function update(id, edits) {
    const track = registry.get(id);
    if (track === undefined) {
      return failed("NOT_FOUND");
    }
    const key = edits.key === undefined ? track.key : edits.key;
    const style = edits.style === undefined ? track.style : edits.style;
    const level = edits.level === undefined ? track.level : edits.level;
    const notes = edits.notes === undefined ? track.notes : edits.notes;
    const updated = applyEdits(track, key, style, level, notes);
    registry.add(updated);
    const version = commit();
    return {
      ok: true,
      lines: [`OK UPDATE id=${id} version=${version} score=${updated.score} harmony=${updated.harmony.length}`],
    };
  }

  function remove(id) {
    if (registry.remove(id) === undefined) {
      return failed("NOT_FOUND");
    }
    const version = commit();
    return {
      ok: true,
      lines: [`OK REMOVE id=${id} version=${version} tracks=${registry.count()}`],
    };
  }

  function rollback(targetVersion) {
    if (!journal.restore(targetVersion, registry)) {
      return failed("RANGE");
    }
    return {
      ok: true,
      lines: [`OK ROLLBACK version=${targetVersion} tracks=${registry.count()}`],
    };
  }

  return { registry, journal, load, harmonize, update, remove, rollback };
}

module.exports = { createOperationEngine, failed };
