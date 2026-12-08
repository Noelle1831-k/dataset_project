"use strict";

const { CliError, decodeChoice, decodeId, decodeInt, rejectUnknown, requireField } = require("./lexer");
const { MOTIFS, BLENDS, buildPattern, revisePattern, alertLabel } = require("./domain");

const ENTITY_KEYS = ["id", "motif", "scale", "rotation", "opacity", "blend", "tiles"];

function decodeEntity(fields) {
  return {
    pid: decodeId(requireField(fields, "id")),
    motif: decodeChoice(requireField(fields, "motif"), MOTIFS),
    scale: decodeInt(requireField(fields, "scale"), 10, 1000),
    rotation: decodeInt(requireField(fields, "rotation"), -180, 180),
    opacity: decodeInt(requireField(fields, "opacity"), 0, 10000),
    blend: decodeChoice(requireField(fields, "blend"), BLENDS),
    tiles: decodeInt(requireField(fields, "tiles"), 1, 64),
  };
}

function createOperations(registry, journal) {
  function define(fields) {
    rejectUnknown(fields, ENTITY_KEYS);
    const values = decodeEntity(fields);
    if (registry.has(values.pid)) throw new CliError("ERR_EXISTS");
    journal.capture(registry);
    const pattern = buildPattern(values);
    registry.add(pattern);
    return [`OK DEFINE id=${pattern.pid} rev=${pattern.rev} score=${pattern.score} alert=${alertLabel(pattern.score, pattern.opacity)}`];
  }

  function update(fields) {
    rejectUnknown(fields, ENTITY_KEYS);
    const pid = decodeId(requireField(fields, "id"));
    if (Object.keys(fields).length === 1) throw new CliError("ERR_ARG");
    const current = registry.get(pid);
    if (!current) throw new CliError("ERR_NOT_FOUND");
    const changes = {};
    if ("motif" in fields) changes.motif = decodeChoice(fields.motif, MOTIFS);
    if ("blend" in fields) changes.blend = decodeChoice(fields.blend, BLENDS);
    if ("scale" in fields) changes.scale = decodeInt(fields.scale, 10, 1000);
    if ("rotation" in fields) changes.rotation = decodeInt(fields.rotation, -180, 180);
    if ("opacity" in fields) changes.opacity = decodeInt(fields.opacity, 0, 10000);
    if ("tiles" in fields) changes.tiles = decodeInt(fields.tiles, 1, 64);
    journal.capture(registry);
    const pattern = revisePattern(current, changes);
    registry.replace(pattern);
    return [`OK UPDATE id=${pattern.pid} rev=${pattern.rev} score=${pattern.score} alert=${alertLabel(pattern.score, pattern.opacity)}`];
  }

  function remove(fields) {
    rejectUnknown(fields, ["id"]);
    const pid = decodeId(requireField(fields, "id"));
    if (!registry.has(pid)) throw new CliError("ERR_NOT_FOUND");
    journal.capture(registry);
    registry.remove(pid);
    return [`OK REMOVE id=${pid}`];
  }

  function rollback(fields) {
    rejectUnknown(fields, ["steps"]);
    const steps = decodeInt(requireField(fields, "steps"), 1, 100000);
    if (!journal.rollback(registry, steps)) throw new CliError("ERR_ROLLBACK_RANGE");
    return [`OK ROLLBACK steps=${steps} remaining=${journal.remaining()}`];
  }

  return { define, update, remove, rollback };
}

module.exports = { createOperations };
