"use strict";
// Mutation policies for creation, image edits, removal, and journal rewind.
const domain = require("./domain");
const { parseInteger, validId } = require("./lexer");

function createOperationEngine(registry, journal) {
  function finish(image, operation, first = 0, second = 0) {
    domain.stamp(image, operation, first, second);
    return `OK EDIT id=${image.id} rev=${image.revision} op=${operation} ` +
      `w=${image.width} h=${image.height}`;
  }

  function create(tokens) {
    if (tokens.length !== 5) return "ERR SYNTAX";
    const id = tokens[1];
    if (!validId(id)) return "ERR ID";
    const width = parseInteger(tokens[2]);
    const height = parseInteger(tokens[3]);
    const background = parseInteger(tokens[4]);
    if (width === null || height === null || background === null) return "ERR TYPE";
    if (!domain.inRange(width, 1, domain.MAX_DIM) ||
        !domain.inRange(height, 1, domain.MAX_DIM)) return "ERR RANGE";
    if (!domain.inRange(background, 0, 255)) return "ERR RANGE";
    if (registry.contains(id)) return "ERR EXISTS";
    registry.create(domain.newImage(id, width, height, background));
    return `OK NEW id=${id} rev=0 w=${width} h=${height} bg=${background}`;
  }

  function crop(image, tokens) {
    if (tokens.length !== 5) return "ERR SYNTAX";
    const width = parseInteger(tokens[3]);
    const height = parseInteger(tokens[4]);
    if (width === null || height === null) return "ERR TYPE";
    if (!domain.inRange(width, 1, image.width) ||
        !domain.inRange(height, 1, image.height)) return "ERR STATE";
    journal.record(image);
    image.width = width;
    image.height = height;
    return finish(image, "CROP", width, height);
  }

  function resize(image, tokens) {
    if (tokens.length !== 5) return "ERR SYNTAX";
    const width = parseInteger(tokens[3]);
    const height = parseInteger(tokens[4]);
    if (width === null || height === null) return "ERR TYPE";
    if (!domain.inRange(width, 1, domain.MAX_DIM) ||
        !domain.inRange(height, 1, domain.MAX_DIM)) return "ERR RANGE";
    journal.record(image);
    image.width = width;
    image.height = height;
    return finish(image, "RESIZE", width, height);
  }

  function rotate(image, tokens) {
    if (tokens.length !== 4) return "ERR SYNTAX";
    const degrees = parseInteger(tokens[3]);
    if (degrees === null) return "ERR TYPE";
    if (![0, 90, 180, 270].includes(degrees)) return "ERR STATE";
    journal.record(image);
    if (degrees === 90 || degrees === 270) {
      const oldWidth = image.width;
      image.width = image.height;
      image.height = oldWidth;
    }
    image.rotation = (image.rotation + degrees) % 360;
    return finish(image, "ROTATE", degrees);
  }

  function tone(image, tokens, operation) {
    if (tokens.length !== 4) return "ERR SYNTAX";
    const delta = parseInteger(tokens[3]);
    if (delta === null) return "ERR TYPE";
    if (!domain.inRange(delta, -100, 100)) return "ERR RANGE";
    journal.record(image);
    if (operation === "BRIGHT") {
      image.bright = Math.max(-100, Math.min(100, image.bright + delta));
    } else {
      image.contrast = Math.max(-100, Math.min(100, image.contrast + delta));
    }
    return finish(image, operation, delta);
  }

  function filter(image, tokens) {
    if (tokens.length !== 4) return "ERR SYNTAX";
    const name = tokens[3].toUpperCase();
    if (!domain.validFilter(name)) return "ERR ARG";
    journal.record(image);
    image.filterName = name;
    return finish(image, "FILTER", domain.FILTER_CODES[name]);
  }

  function text(image, tokens) {
    if (tokens.length !== 6) return "ERR SYNTAX";
    const x = parseInteger(tokens[3]);
    const y = parseInteger(tokens[4]);
    const length = parseInteger(tokens[5]);
    if (x === null || y === null || length === null) return "ERR TYPE";
    if (!domain.inRange(length, 1, 64)) return "ERR RANGE";
    if (!domain.inRange(x, 0, image.width - 1) ||
        !domain.inRange(y, 0, image.height - 1)) return "ERR STATE";
    if (image.texts >= domain.MAX_TEXT) return "ERR LIMIT";
    journal.record(image);
    image.texts += 1;
    image.textlen += length;
    return finish(image, "TEXT", x, length);
  }

  function shape(image, tokens) {
    if (tokens.length !== 5) return "ERR SYNTAX";
    const kind = tokens[3].toUpperCase();
    const size = parseInteger(tokens[4]);
    if (size === null) return "ERR TYPE";
    if (!domain.validShape(kind)) return "ERR ARG";
    if (!domain.inRange(size, 1, 512)) return "ERR RANGE";
    if (image.shapes >= domain.MAX_SHAPES) return "ERR LIMIT";
    journal.record(image);
    image.shapes += 1;
    image.area += size * size;
    return finish(image, "SHAPE", size, size);
  }

  function edit(tokens) {
    if (tokens.length < 4) return "ERR SYNTAX";
    const id = tokens[1];
    const operation = tokens[2].toUpperCase();
    if (!validId(id)) return "ERR ID";
    const image = registry.get(id);
    if (image === undefined) return "ERR NOT_FOUND";
    if (!image.active) return "ERR STATE";
    if (operation === "CROP") return crop(image, tokens);
    if (operation === "RESIZE") return resize(image, tokens);
    if (operation === "ROTATE") return rotate(image, tokens);
    if (operation === "BRIGHT") return tone(image, tokens, "BRIGHT");
    if (operation === "CONTRAST") return tone(image, tokens, "CONTRAST");
    if (operation === "FILTER") return filter(image, tokens);
    if (operation === "TEXT") return text(image, tokens);
    if (operation === "SHAPE") return shape(image, tokens);
    return "ERR ARG";
  }

  function remove(tokens) {
    if (tokens.length !== 2) return "ERR SYNTAX";
    const id = tokens[1];
    if (!validId(id)) return "ERR ID";
    const image = registry.get(id);
    if (image === undefined) return "ERR NOT_FOUND";
    if (!image.active) return "ERR STATE";
    journal.record(image);
    image.active = false;
    return `OK REMOVE id=${id} rev=${image.revision}`;
  }

  function undo(tokens) {
    if (tokens.length !== 2 && tokens.length !== 3) return "ERR SYNTAX";
    const id = tokens[1];
    if (!validId(id)) return "ERR ID";
    if (!registry.contains(id)) return "ERR NOT_FOUND";
    const steps = tokens.length === 2 ? 1 : parseInteger(tokens[2]);
    if (steps === null) return "ERR TYPE";
    if (!domain.inRange(steps, 1, 100)) return "ERR RANGE";
    const error = journal.rewind(registry, id, steps);
    if (error !== null) return "ERR " + error;
    const image = registry.get(id);
    return `OK UNDO id=${id} rev=${image.revision} steps=${steps} ` +
      `state=${domain.stateName(image)}`;
  }

  return { create, edit, remove, undo };
}

module.exports = { createOperationEngine };
