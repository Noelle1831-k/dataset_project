"use strict";
const { MAX_ITEMS, outerDims, visibleArea } = require("./domain");
const { FRAMES, validId, decodeChoice, decodeField, decodeInt } = require("./lexer");

function fail(code) {
  return { ok: false, mutated: false, lines: ["ERR " + code] };
}

function createOperationEngine(registry) {
  let mutated = false;
  const done = (lines) => {
    mutated = true;
    return { ok: true, mutated: true, lines };
  };
  return {
    get mutated() { return mutated; },
    reset() { mutated = false; },
    register(args) {
      mutated = false;
      if (args.length !== 4) return fail("BAD_ARGS");
      const [id, widthToken, heightToken, frameToken] = args;
      if (!validId(id)) return fail("BAD_ARGS");
      const width = decodeInt(widthToken, 1, 4000);
      const height = decodeInt(heightToken, 1, 4000);
      const frame = decodeChoice(frameToken, FRAMES);
      if (width === null || height === null || frame === null) return fail("BAD_ARGS");
      if (registry.find(id)) return fail("DUP_ID");
      if (registry.count() >= MAX_ITEMS) return fail("CAPACITY");
      const photo = { id, native_w: width, native_h: height, frame,
        x: 0, y: 0, scale_bp: 10000, layer: 0, rotation: 0, placed: false };
      registry.add(photo);
      return done([`OK REGISTER id=${id} native=${width}x${height} frame=${frame}`]);
    },
    place(args) {
      mutated = false;
      if (args.length !== 5) return fail("BAD_ARGS");
      const [id, xToken, yToken, scaleToken, layerToken] = args;
      if (!validId(id)) return fail("BAD_ARGS");
      const photo = registry.find(id);
      if (!photo) return fail("NOT_FOUND");
      if (photo.placed) return fail("ALREADY_PLACED");
      const x = decodeInt(xToken, -12000, 12000);
      const y = decodeInt(yToken, -12000, 12000);
      const scale = decodeInt(scaleToken, 1000, 20000);
      const layer = decodeInt(layerToken, 0, 9);
      if (x === null || y === null || scale === null || layer === null) return fail("BAD_ARGS");
      Object.assign(photo, { x, y, scale_bp: scale, layer, placed: true });
      const [width, height] = outerDims(photo);
      return done([`OK PLACE id=${id} outer=${width}x${height} area=${visibleArea(photo)} layer=${layer}`]);
    },
    update(args) {
      mutated = false;
      if (args.length < 2 || args.length > 7 || !validId(args[0])) return fail("BAD_ARGS");
      const id = args[0];
      const changes = {};
      const allowed = ["frame", "scale", "layer", "x", "y", "rotation"];
      for (const fragment of args.slice(1)) {
        const [key, raw] = decodeField(fragment);
        if (!key || !allowed.includes(key) || Object.prototype.hasOwnProperty.call(changes, key)) {
          return fail("BAD_ARGS");
        }
        let value = null;
        if (key === "frame") value = decodeChoice(raw, FRAMES);
        else if (key === "rotation") value = decodeInt(raw, 0, 270);
        else if (key === "scale") value = decodeInt(raw, 1000, 20000);
        else if (key === "layer") value = decodeInt(raw, 0, 9);
        else value = decodeInt(raw, -12000, 12000);
        if (key === "rotation" && ![0, 90, 180, 270].includes(value)) value = null;
        if (value === null) return fail("BAD_ARGS");
        changes[key] = value;
      }
      const photo = registry.find(id);
      if (!photo) return fail("NOT_FOUND");
      if (!photo.placed && Object.keys(changes).some((key) => key !== "frame")) return fail("NOT_PLACED");
      for (const [key, value] of Object.entries(changes)) {
        photo[key === "scale" ? "scale_bp" : key] = value;
      }
      const [width, height] = outerDims(photo);
      return done([`OK UPDATE id=${id} frame=${photo.frame} scale=${photo.scale_bp} layer=${photo.layer} `
        + `x=${photo.x} y=${photo.y} rot=${photo.rotation} outer=${width}x${height} area=${visibleArea(photo)}`]);
    },
    remove(args) {
      mutated = false;
      if (args.length !== 1 || !validId(args[0])) return fail("BAD_ARGS");
      if (!registry.remove(args[0])) return fail("NOT_FOUND");
      return done([`OK REMOVE id=${args[0]}`]);
    },
  };
}

module.exports = { createOperationEngine };
