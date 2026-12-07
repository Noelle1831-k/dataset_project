"use strict";

// Factory-style mutation engine with threshold checks and journal snapshots.
const { ProtocolError, parseInteger, requireExact } = require("./lexer");
const {
  applyAdjustment,
  applyStyle,
  buildPhoto,
  checkFrame,
  clonePhoto,
  createTemplate,
  photoArea,
} = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  let registry = createRegistry();
  const journal = createJournal();

  function createLayout(fields) {
    const template = createTemplate(fields);
    if (registry.getTemplateOrNull(template.id) !== null) {
      throw new ProtocolError("EXISTS");
    }
    journal.record(registry);
    registry.addTemplate(template);
    return [`OK CREATE id=${template.id} slots=${template.capacity}`];
  }

  function placePhoto(fields) {
    if (fields.template === undefined) {
      throw new ProtocolError("SYNTAX");
    }
    const template = registry.getTemplate(fields.template);
    const photo = buildPhoto(fields, template);
    if (registry.getPhotoOrNull(photo.id) !== null) {
      throw new ProtocolError("EXISTS");
    }
    if (registry.slotUsed(photo.templateId, photo.slot)) {
      throw new ProtocolError("FULL");
    }
    journal.record(registry);
    registry.addPhoto(photo);
    return [`OK PLACE id=${photo.id} template=${photo.templateId}` +
      ` slot=${photo.slot} area=${photoArea(photo)}`];
  }

  function adjustPhoto(fields) {
    requireExact(fields, ["id"], ["x", "y", "w", "h"]);
    const photo = registry.getPhoto(fields.id);
    const template = registry.getTemplate(photo.templateId);
    const candidate = clonePhoto(photo);
    applyAdjustment(candidate, fields);
    checkFrame(candidate.x, candidate.y, candidate.w, candidate.h,
      template.canvasW, template.canvasH);
    journal.record(registry);
    registry.replacePhoto(candidate);
    return [`OK ADJUST id=${candidate.id} frame=${candidate.x},${candidate.y},` +
      `${candidate.w},${candidate.h} area=${photoArea(candidate)}`];
  }

  function stylePhoto(fields) {
    requireExact(fields, ["id", "border", "effect"]);
    const photo = registry.getPhoto(fields.id);
    const candidate = clonePhoto(photo);
    applyStyle(candidate, fields);
    journal.record(registry);
    registry.replacePhoto(candidate);
    return [`OK STYLE id=${candidate.id} border=${candidate.border}` +
      ` effect=${candidate.effect}`];
  }

  function rollbackState(fields) {
    requireExact(fields, [], ["steps"]);
    const steps = parseInteger(fields.steps === undefined ? "1" : fields.steps, 1, 100);
    const restored = journal.rollback(registry, steps);
    registry = restored.registry;
    return [`OK ROLLBACK steps=${restored.actual}` +
      ` remaining=${journal.remaining()}`];
  }

  function apply(command, fields) {
    if (command === "CREATE") {
      return createLayout(fields);
    }
    if (command === "PLACE") {
      return placePhoto(fields);
    }
    if (command === "ADJUST") {
      return adjustPhoto(fields);
    }
    if (command === "STYLE") {
      return stylePhoto(fields);
    }
    if (command === "ROLLBACK") {
      return rollbackState(fields);
    }
    throw new ProtocolError("SYNTAX");
  }

  const state = {
    getRegistry() {
      return registry;
    },
  };
  return { apply, state };
}

module.exports = { createOperationEngine };
