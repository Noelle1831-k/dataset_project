// Domain constants, track factory, score calculation, and status policy.
const STATUS_SYNCED = "SYNCED";
const STATUS_REVIEW = "REVIEW";
const STATUS_CRITICAL = "CRITICAL";
const MIN_CUES = 1;
const MAX_CUES = 50000;
const MIN_OFFSET = -200000;
const MAX_OFFSET = 200000;
const MIN_CONFIDENCE = 0;
const MAX_CONFIDENCE = 10000;
const FIELD_ORDER = ["lang", "cues", "offset", "confidence"];

function createTrack(id, lang, cues, offset, confidence) {
  return { id, lang, cues, offset, confidence };
}

function computeScore(track) {
  const penalty = Math.min(4000, Math.floor(Math.abs(track.offset) / 10));
  const bonus = Math.min(1000, Math.floor(track.cues / 10));
  const value = track.confidence + bonus - penalty;
  return Math.max(0, Math.min(10000, value));
}

function classifyStatus(track) {
  const score = computeScore(track);
  if (score >= 8000) return STATUS_SYNCED;
  if (score >= 5000) return STATUS_REVIEW;
  return STATUS_CRITICAL;
}

function cloneTrack(track) {
  return createTrack(track.id, track.lang, track.cues, track.offset, track.confidence);
}

function trackInvariant(track) {
  return track.cues >= MIN_CUES && track.cues <= MAX_CUES
    && track.offset >= MIN_OFFSET && track.offset <= MAX_OFFSET
    && track.confidence >= MIN_CONFIDENCE && track.confidence <= MAX_CONFIDENCE;
}

module.exports = {
  STATUS_SYNCED, STATUS_REVIEW, STATUS_CRITICAL,
  MIN_CUES, MAX_CUES, MIN_OFFSET, MAX_OFFSET,
  MIN_CONFIDENCE, MAX_CONFIDENCE, FIELD_ORDER,
  createTrack, computeScore, classifyStatus, cloneTrack, trackInvariant,
};
