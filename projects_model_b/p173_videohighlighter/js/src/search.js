"use strict";

// Predicate filtering, deterministic ordering, and budgeted reel selection.
function intervalsConflict(left, right) {
  return left.start < right.end && right.start < left.end;
}

function candidateCompare(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.length() !== right.length()) {
    return left.length() - right.length();
  }
  if (left.start !== right.start) {
    return left.start - right.start;
  }
  return left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0;
}

function selectReel(video, budget) {
  const ordered = Array.from(video.segments.values()).sort(candidateCompare);
  const chosen = [];
  let used = 0;
  for (let index = 0; index < ordered.length; index += 1) {
    const segment = ordered[index];
    if (segment.length() > budget - used) {
      continue;
    }
    let blocked = false;
    for (let picked = 0; picked < chosen.length; picked += 1) {
      if (intervalsConflict(segment, chosen[picked])) {
        blocked = true;
        break;
      }
    }
    if (blocked) {
      continue;
    }
    chosen.push(segment);
    used += segment.length();
  }
  chosen.sort((left, right) => {
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    return left.sid < right.sid ? -1 : left.sid > right.sid ? 1 : 0;
  });
  return { selected: chosen, used };
}

function rankVideos(registry, topK, minTotal, minSegments) {
  const rows = [];
  registry.allVideos().forEach((video) => {
    const total = video.totalScore();
    const count = video.count();
    if (total >= minTotal && count >= minSegments) {
      rows.push({ video, total, count });
    }
  });
  rows.sort((left, right) => {
    if (left.total !== right.total) {
      return right.total - left.total;
    }
    if (left.count !== right.count) {
      return right.count - left.count;
    }
    return left.video.videoId < right.video.videoId
      ? -1
      : left.video.videoId > right.video.videoId
        ? 1
        : 0;
  });
  return rows.slice(0, topK);
}

module.exports = { intervalsConflict, selectReel, rankVideos };
