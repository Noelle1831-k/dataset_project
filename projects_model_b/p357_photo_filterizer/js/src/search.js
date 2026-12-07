"use strict";

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function inRange(value, minimum, maximum) {
  if (minimum !== undefined && value < minimum) {
    return false;
  }
  if (maximum !== undefined && value > maximum) {
    return false;
  }
  return true;
}

function passes(photo, filterName, minimum, maximum) {
  if (filterName !== undefined && photo.filterName !== filterName) {
    return false;
  }
  return inRange(photo.intensity, minimum, maximum);
}

function selectPhotos(photos, filterName, minimum, maximum) {
  return photos.filter((photo) => passes(photo, filterName, minimum, maximum));
}

function orderPhotos(photos, order) {
  const copy = photos.slice();
  if (order === "score") {
    return copy.sort((left, right) => scoreOf(left) - scoreOf(right) || compareIds(left.photoId, right.photoId));
  }
  if (order === "intensity") {
    return copy.sort((left, right) => left.intensity - right.intensity || compareIds(left.photoId, right.photoId));
  }
  return copy.sort((left, right) => compareIds(left.photoId, right.photoId));
}

function scoreOf(photo) {
  return Math.floor(photo.pixels / 100) + photo.intensity * 7 + photo.revisions * 3;
}

function leaderboard(photos, top) {
  const copy = photos.slice();
  copy.sort((left, right) => {
    const byScore = scoreOf(right) - scoreOf(left);
    if (byScore !== 0) {
      return byScore;
    }
    const byRevision = right.revisions - left.revisions;
    if (byRevision !== 0) {
      return byRevision;
    }
    return compareIds(left.photoId, right.photoId);
  });
  return copy.slice(0, Math.max(0, top));
}

function truncate(photos, top) {
  if (top === undefined || top < 0) {
    return [];
  }
  return photos.slice(0, top);
}

module.exports = { compareIds, inRange, passes, selectPhotos, orderPhotos, leaderboard, scoreOf, truncate };
