"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { MAX_ENTITIES } = require("./registry");

function failed(code) {
  return { ok: false, code, lines: [] };
}

function succeeded(line) {
  return { ok: true, code: "", lines: [line] };
}

function createOperationEngine(registry) {
  function create(tokens) {
    if (tokens.length < 4 || tokens.length > 6) {
      return failed("SYNTAX");
    }
    const [ident, widthText, heightText, title] = tokens;
    if (!lexer.validIdentifier(ident) || !lexer.validTitle(title)) {
      return failed("ARG");
    }
    const width = lexer.parseIntStrict(widthText);
    const height = lexer.parseIntStrict(heightText);
    if (!lexer.inRange(width, domain.DIM_MIN, domain.DIM_MAX)
      || !lexer.inRange(height, domain.DIM_MIN, domain.DIM_MAX)) {
      return failed("ARG");
    }
    let style = "CLEAN";
    let filterName = "NONE";
    const seen = new Set();
    for (const token of tokens.slice(4)) {
      const pair = lexer.parseKeyValue(token);
      if (pair === null || seen.has(pair.key)) {
        return failed("ARG");
      }
      seen.add(pair.key);
      if (pair.key === "style" && domain.STYLES.includes(pair.value)) {
        style = pair.value;
      } else if (pair.key === "filter" && domain.FILTERS.includes(pair.value)) {
        filterName = pair.value;
      } else {
        return failed("ARG");
      }
    }
    if (registry.has(ident)) {
      return failed("EXISTS");
    }
    if (registry.count() >= MAX_ENTITIES) {
      return failed("LIMIT");
    }
    const entity = domain.buildEntity(ident, width, height, title, style, filterName);
    if (!registry.add(entity)) {
      return failed("LIMIT");
    }
    return succeeded(`OK CREATE id=${ident} revision=1`);
  }

  function update(tokens) {
    if (tokens.length < 2) {
      return failed("SYNTAX");
    }
    const ident = tokens[0];
    if (!lexer.validIdentifier(ident)) {
      return failed("ARG");
    }
    const current = registry.get(ident);
    if (current === undefined) {
      return failed("NOT_FOUND");
    }
    const changes = {};
    const seen = new Set();
    for (const token of tokens.slice(1)) {
      const pair = lexer.parseKeyValue(token);
      if (pair === null || seen.has(pair.key)) {
        return failed("ARG");
      }
      seen.add(pair.key);
      if (pair.key === "width" || pair.key === "height") {
        const number = lexer.parseIntStrict(pair.value);
        if (!lexer.inRange(number, domain.DIM_MIN, domain.DIM_MAX)) {
          return failed("ARG");
        }
        changes[pair.key] = number;
      } else if (pair.key === "title" && lexer.validTitle(pair.value)) {
        changes.title = pair.value;
      } else if (pair.key === "style" && domain.STYLES.includes(pair.value)) {
        changes.style = pair.value;
      } else if (pair.key === "filter" && domain.FILTERS.includes(pair.value)) {
        changes.filter = pair.value;
      } else {
        return failed("ARG");
      }
    }
    if (changes.width !== undefined) {
      current.width = changes.width;
    }
    if (changes.height !== undefined) {
      current.height = changes.height;
    }
    if (changes.title !== undefined) {
      current.title = changes.title;
    }
    if (changes.style !== undefined) {
      current.style = changes.style;
    }
    if (changes.filter !== undefined) {
      current.filterName = changes.filter;
    }
    current.state = "DRAFT";
    current.score = 0;
    current.checksum = 0;
    current.revision += 1;
    return succeeded(`OK UPDATE id=${ident} revision=${current.revision}`);
  }

  function remove(tokens) {
    if (tokens.length !== 1) {
      return failed("SYNTAX");
    }
    const ident = tokens[0];
    if (!lexer.validIdentifier(ident)) {
      return failed("ARG");
    }
    if (!registry.has(ident)) {
      return failed("NOT_FOUND");
    }
    registry.remove(ident);
    return succeeded(`OK REMOVE id=${ident}`);
  }

  function render(tokens) {
    if (tokens.length !== 1) {
      return failed("SYNTAX");
    }
    const ident = tokens[0];
    if (!lexer.validIdentifier(ident)) {
      return failed("ARG");
    }
    const current = registry.get(ident);
    if (current === undefined) {
      return failed("NOT_FOUND");
    }
    domain.applyRender(current);
    const line = `OK RENDER id=${ident} score=${current.score} `
      + `checksum=${current.checksum} state=READY`;
    return succeeded(line);
  }

  return { create, update, remove, render };
}

module.exports = { createOperationEngine };
