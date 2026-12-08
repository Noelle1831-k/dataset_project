const PENDING = "PENDING";
const ACTIVE = "ACTIVE";
const BLOCKED = "BLOCKED";
const REVIEW = "REVIEW";
const READY = "READY";
const FINALIZED = "FINALIZED";
const STATUSES = Object.freeze([PENDING, ACTIVE, BLOCKED, REVIEW, READY, FINALIZED]);
const QUALITY_FLOOR = 2500;
const READY_QUALITY = 8000;

function createJob(id, lang, total, chars) {
  return { id, lang, total, chars, translated: 0, quality: 0, attempts: 0, status: PENDING, finalScore: -1 };
}

function snapshotJob(job) {
  return {
    id: job.id,
    lang: job.lang,
    total: job.total,
    chars: job.chars,
    translated: job.translated,
    quality: job.quality,
    attempts: job.attempts,
    status: job.status,
    finalScore: job.finalScore,
  };
}

function jobFromSnapshot(snapshot) {
  return {
    id: snapshot.id,
    lang: snapshot.lang,
    total: snapshot.total,
    chars: snapshot.chars,
    translated: snapshot.translated,
    quality: snapshot.quality,
    attempts: snapshot.attempts,
    status: snapshot.status,
    finalScore: snapshot.finalScore,
  };
}

function deriveStatus(translated, quality, total) {
  if (quality < QUALITY_FLOOR) {
    return BLOCKED;
  }
  if (translated >= total && quality >= READY_QUALITY) {
    return READY;
  }
  if (translated >= total) {
    return REVIEW;
  }
  if (translated > 0) {
    return ACTIVE;
  }
  return PENDING;
}

function coverageBps(job) {
  if (job.total <= 0) {
    return 0;
  }
  return Math.floor(job.translated * 10000 / job.total);
}

function projectedScore(job) {
  let efficiency = 10000 - (job.attempts - 1) * 400;
  if (efficiency < 0) {
    efficiency = 0;
  }
  return Math.floor((job.quality * 6 + coverageBps(job) * 3 + efficiency) / 10);
}

function scoreOf(job) {
  return job.finalScore >= 0 ? job.finalScore : projectedScore(job);
}

function progressText(job) {
  return `${job.translated}/${job.total}`;
}

module.exports = {
  PENDING, ACTIVE, BLOCKED, REVIEW, READY, FINALIZED, STATUSES, QUALITY_FLOOR, READY_QUALITY,
  createJob, snapshotJob, jobFromSnapshot, deriveStatus, coverageBps, projectedScore, scoreOf, progressText,
};
