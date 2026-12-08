"use strict";

const { makeFilter, makeImage, composeColor, lumaOf, layerEffect } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { summarize, renderMixLine } = require("./metrics");
const { searchPresets } = require("./search");
const { decodeRange, expectCount, validCategory, validId } = require("./lexer");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal(registry);

  function define(tokens) {
    if (!expectCount(tokens, 7)) {
      return ["ERR ARG"];
    }
    const filterId = tokens[1];
    if (!validId(filterId)) {
      return ["ERR ARG"];
    }
    const category = tokens[2];
    if (!validCategory(category)) {
      return ["ERR CATEGORY"];
    }
    const strength = decodeRange(tokens[3], 0, 10000);
    if (!strength.ok) {
      return ["ERR RANGE"];
    }
    const shifts = [tokens[4], tokens[5], tokens[6]]
      .map((token) => decodeRange(token, -255, 255));
    if (shifts.some((item) => !item.ok)) {
      return ["ERR RANGE"];
    }
    const updated = registry.getFilter(filterId) !== undefined;
    if (!journal.recordFilter(filterId)) {
      return ["ERR HISTORY"];
    }
    registry.putFilter(makeFilter(filterId, category, strength.value,
      shifts[0].value, shifts[1].value, shifts[2].value));
    const delta = shifts.map((shift) => shift.value).join(",");
    return [`OK DEFINE ${filterId} category=${category} strength=${strength.value} `
      + `delta=${delta} updated=${updated ? 1 : 0}`];
  }

  function load(tokens) {
    if (!expectCount(tokens, 7)) {
      return ["ERR ARG"];
    }
    const imageId = tokens[1];
    if (!validId(imageId)) {
      return ["ERR ARG"];
    }
    const values = [decodeRange(tokens[2], 1, 4096), decodeRange(tokens[3], 1, 4096),
      decodeRange(tokens[4], 0, 255), decodeRange(tokens[5], 0, 255),
      decodeRange(tokens[6], 0, 255)];
    if (values.some((item) => !item.ok)) {
      return ["ERR RANGE"];
    }
    if (registry.getImage(imageId) !== undefined) {
      return ["ERR EXISTS"];
    }
    if (!journal.recordImage(imageId)) {
      return ["ERR HISTORY"];
    }
    const nums = values.map((item) => item.value);
    registry.putImage(makeImage(imageId, nums[0], nums[1], nums[2], nums[3], nums[4]));
    return [`OK LOAD ${imageId} size=${nums[0]}x${nums[1]} base=${nums[2]},${nums[3]},${nums[4]}`];
  }

  function apply(tokens) {
    if (!expectCount(tokens, 4)) {
      return ["ERR ARG"];
    }
    const imageId = tokens[1];
    const filterId = tokens[2];
    if (!validId(imageId) || !validId(filterId)) {
      return ["ERR ARG"];
    }
    const image = registry.getImage(imageId);
    if (image === undefined) {
      return ["ERR NOTFOUND"];
    }
    const preset = registry.getFilter(filterId);
    if (preset === undefined) {
      return ["ERR NOTFOUND"];
    }
    const mix = decodeRange(tokens[3], 1, 10000);
    if (!mix.ok) {
      return ["ERR RANGE"];
    }
    if (image.layers.length >= 16) {
      return ["ERR FULL"];
    }
    if (!journal.recordImage(imageId)) {
      return ["ERR HISTORY"];
    }
    image.layers.push({ filterId, mixBp: mix.value });
    image.revision += 1;
    return [`OK APPLY ${imageId} slot=${image.layers.length} filter=${filterId} mix=${mix.value}`];
  }

  function adjust(tokens) {
    if (!expectCount(tokens, 4)) {
      return ["ERR ARG"];
    }
    const imageId = tokens[1];
    if (!validId(imageId)) {
      return ["ERR ARG"];
    }
    const image = registry.getImage(imageId);
    if (image === undefined) {
      return ["ERR NOTFOUND"];
    }
    const slot = decodeRange(tokens[2], 1, 16);
    if (!slot.ok || slot.value > image.layers.length) {
      return ["ERR SLOT"];
    }
    const mix = decodeRange(tokens[3], 0, 10000);
    if (!mix.ok) {
      return ["ERR RANGE"];
    }
    if (!journal.recordImage(imageId)) {
      return ["ERR HISTORY"];
    }
    if (mix.value === 0) {
      image.layers.splice(slot.value - 1, 1);
      image.revision += 1;
      return [`OK ADJUST ${imageId} slot=${slot.value} removed=1`];
    }
    image.layers[slot.value - 1].mixBp = mix.value;
    image.revision += 1;
    return [`OK ADJUST ${imageId} slot=${slot.value} mix=${mix.value}`];
  }

  function inspect(tokens) {
    if (!expectCount(tokens, 2)) {
      return ["ERR ARG"];
    }
    const imageId = tokens[1];
    if (!validId(imageId)) {
      return ["ERR ARG"];
    }
    const image = registry.getImage(imageId);
    if (image === undefined) {
      return ["ERR NOTFOUND"];
    }
    const color = composeColor(image, registry.filterMap());
    const lines = [
      `IMAGE ${imageId} size=${image.width}x${image.height} `
        + `base=${image.red},${image.green},${image.blue} layers=${image.layers.length} `
        + `revision=${image.revision}`,
      `RESULT rgb=${color[0]},${color[1]},${color[2]} luma=${lumaOf(color[0], color[1], color[2])}`,
      renderMixLine(image.layers.map((layer) => layer.mixBp)),
    ];
    image.layers.forEach((layer, index) => {
      const preset = registry.getFilter(layer.filterId);
      if (preset !== undefined) {
        const effect = layerEffect(preset, layer.mixBp);
        lines.push(`LAYER slot=${index + 1} filter=${layer.filterId} mix=${layer.mixBp} `
          + `effect=${effect[0]},${effect[1]},${effect[2]}`);
      }
    });
    return lines;
  }

  function search(tokens) {
    if (!expectCount(tokens, 3)) {
      return ["ERR ARG"];
    }
    const category = tokens[1];
    if (category !== "ALL" && !validCategory(category)) {
      return ["ERR CATEGORY"];
    }
    const minimum = decodeRange(tokens[2], 0, 10000);
    if (!minimum.ok) {
      return ["ERR RANGE"];
    }
    return searchPresets(registry, category, minimum.value);
  }

  function rollback(tokens) {
    if (!expectCount(tokens, 2)) {
      return ["ERR ARG"];
    }
    const steps = decodeRange(tokens[1], 1, 1000000);
    if (!steps.ok) {
      return ["ERR RANGE"];
    }
    const undone = journal.rollback(steps.value);
    return [`ROLLBACK undone=${undone} remaining=${journal.size()}`];
  }

  return { define, load, apply, adjust, inspect, search, rollback };
}

module.exports = { createEngine };
