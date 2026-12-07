"use strict";

// Dictionary-backed entity repository with immutable-enough cloning.
const { createSegment, createVideo } = require("./domain");

function createRegistry() {
  const videos = new Map();

  function addVideo(video) {
    videos.set(video.videoId, video);
  }

  function getVideo(videoId) {
    return videos.get(videoId);
  }

  function allVideos() {
    return Array.from(videos.values());
  }

  function videoCount() {
    return videos.size;
  }

  function segmentCount() {
    let total = 0;
    videos.forEach((video) => {
      total += video.count();
    });
    return total;
  }

  function clone() {
    const copy = createRegistry();
    videos.forEach((video) => {
      const cloned = createVideo(video.videoId, video.duration);
      video.segments.forEach((segment) => {
        cloned.segments.set(
          segment.sid,
          createSegment(segment.sid, segment.start, segment.end, segment.score)
        );
      });
      copy.addVideo(cloned);
    });
    return copy;
  }

  return { addVideo, getVideo, allVideos, videoCount, segmentCount, clone };
}

module.exports = { createRegistry };
