"use strict";

const { ProtocolError } = require("./lexer");
const {
  MAX_MOTIFS,
  MAX_PANELS,
  createPanel,
} = require("./domain");

function raise(code) {
  throw new ProtocolError(code);
}

function createRegistry() {
  const motifs = new Map();
  const panels = new Map();
  const stats = {
    defines: 0,
    frames: 0,
    applies: 0,
    customizes: 0,
    removes: 0,
    rollbacks: 0,
  };

  function addMotif(motif) {
    if (motifs.has(motif.ident)) {
      raise("EXISTS");
    }
    if (motifs.size >= MAX_MOTIFS) {
      raise("LIMIT");
    }
    motifs.set(motif.ident, motif);
    stats.defines += 1;
    return motif;
  }

  function getMotif(ident) {
    const found = motifs.get(ident);
    if (found === undefined) {
      raise("NO_MOTIF");
    }
    return found;
  }

  function addPanel(name, width, height) {
    if (panels.has(name)) {
      raise("EXISTS");
    }
    if (panels.size >= MAX_PANELS) {
      raise("LIMIT");
    }
    const panel = createPanel(name, width, height);
    panels.set(name, panel);
    stats.frames += 1;
    return panel;
  }

  function getPanel(name) {
    const found = panels.get(name);
    if (found === undefined) {
      raise("NO_PANEL");
    }
    return found;
  }

  function slotIndex(panel, slot) {
    for (let index = 0; index < panel.placements.length; index += 1) {
      if (panel.placements[index].slot === slot) {
        return index;
      }
    }
    raise("NO_SLOT");
    return -1;
  }

  function library() {
    return Array.from(motifs.values());
  }

  function bump(key) {
    stats[key] += 1;
    return stats[key];
  }

  return { addMotif, getMotif, addPanel, getPanel, slotIndex, library, bump, stats };
}

module.exports = { createRegistry };
