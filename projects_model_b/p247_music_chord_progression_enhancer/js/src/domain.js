"use strict";

const ROOTS = ["C", "D", "E", "F", "G", "A", "B"];
const QUALITIES = ["maj", "min", "sus4", "min7", "dom7", "dim7"];
const TENSION = { maj: 100, min: 120, sus4: 140, min7: 160, dom7: 180, dim7: 220 };
const BONUS = [30, 10, 50, 20, 40, 25, 15];
const EXTENSION = { maj: "dom7", min: "min7", sus4: "maj", min7: "dim7", dom7: "sus4", dim7: "min7" };

function rootIndex(root) {
  return ROOTS.indexOf(root);
}

function intervalBonus(previousRoot, root) {
  if (previousRoot === null || previousRoot === undefined) {
    return 0;
  }
  const distance = Math.abs(rootIndex(previousRoot) - rootIndex(root));
  const folded = Math.min(distance, 7 - distance);
  return BONUS[folded];
}

function harmonicScore(root, quality, beats, previousRoot) {
  return TENSION[quality] + intervalBonus(previousRoot, root) + beats * 5;
}

function createChord(cid, root, quality, beats, seq) {
  if (!ROOTS.includes(root) || !QUALITIES.includes(quality) || beats < 1 || beats > 16 || seq < 0) {
    throw new Error("ERR BAD_VALUE");
  }
  return { cid, root, quality, beats, seq };
}

function cloneChord(chord) {
  return createChord(chord.cid, chord.root, chord.quality, chord.beats, chord.seq);
}

function chordScore(chord, previousRoot) {
  return harmonicScore(chord.root, chord.quality, chord.beats, previousRoot);
}

function renderChord(chord, previousRoot) {
  return `CHORD ${chord.cid} ${chord.root} ${chord.quality} ${chord.beats} ${chordScore(chord, previousRoot)}`;
}

module.exports = {
  ROOTS,
  QUALITIES,
  TENSION,
  EXTENSION,
  rootIndex,
  intervalBonus,
  harmonicScore,
  createChord,
  cloneChord,
  chordScore,
  renderChord,
};
