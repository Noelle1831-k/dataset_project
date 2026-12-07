"use strict";

// Domain entity builders and range invariants for highlight candidates.
const DURATION_MIN = 1000;
const DURATION_MAX = 3600000;
const SCORE_MIN = 0;
const SCORE_MAX = 10000;
const SEGMENT_MIN_MS = 100;
const MAX_SEGMENTS = 1000;

function createSegment(sid, start, end, score) {
  const segment = {
    sid,
    start,
    end,
    score,
    length() {
      return this.end - this.start;
    }
  };
  return segment;
}

function createVideo(videoId, duration) {
  const segments = new Map();
  return {
    videoId,
    duration,
    segments,
    count() {
      return this.segments.size;
    },
    totalScore() {
      let total = 0;
      this.segments.forEach((segment) => {
        total += segment.score;
      });
      return total;
    }
  };
}

function validDuration(duration) {
  return duration >= DURATION_MIN && duration <= DURATION_MAX;
}

function validScore(score) {
  return score >= SCORE_MIN && score <= SCORE_MAX;
}

function validInterval(start, end, duration) {
  return start >= 0 && start < end && end <= duration && end - start >= SEGMENT_MIN_MS;
}

function findSegment(video, sid) {
  if (video === null || video === undefined) {
    return undefined;
  }
  return video.segments.get(sid);
}

module.exports = {
  DURATION_MIN,
  DURATION_MAX,
  SCORE_MIN,
  SCORE_MAX,
  SEGMENT_MIN_MS,
  MAX_SEGMENTS,
  createSegment,
  createVideo,
  validDuration,
  validScore,
  validInterval,
  findSegment
};
