"use strict";

const MAX_VIDEOS = 64;
const MAX_SEGS = 400;
const MAX_HISTORY = 32;

class Video {
  constructor(vid, title, duration) {
    this.vid = vid;
    this.title = title;
    this.duration = duration;
    this.font = "sans";
    this.size = 24;
    this.color = "white";
    this.segs = [];
  }
}

class Segment {
  constructor(sid, vid, start, end, text) {
    this.sid = sid;
    this.vid = vid;
    this.start = start;
    this.end = end;
    this.text = text;
  }
}

function newStore() {
  return {
    videos: new Map(),
    order: [],
    nextSid: 1,
    history: [],
    segCount: 0
  };
}

function getVideo(st, vid) {
  if (vid === null) {
    return null;
  }
  return st.videos.get(vid) || null;
}

function getSegment(st, sid) {
  for (const vid of st.order) {
    const video = st.videos.get(vid);
    if (!video) {
      continue;
    }
    for (const seg of video.segs) {
      if (seg.sid === sid) {
        return seg;
      }
    }
  }
  return null;
}

function insertSegment(st, seg) {
  const video = st.videos.get(seg.vid);
  if (!video) {
    return false;
  }
  video.segs.push(seg);
  st.segCount += 1;
  return true;
}

function removeSegment(st, sid) {
  for (const vid of st.order) {
    const video = st.videos.get(vid);
    if (!video) {
      continue;
    }
    for (let index = 0; index < video.segs.length; index += 1) {
      if (video.segs[index].sid === sid) {
        const seg = video.segs[index];
        video.segs.splice(index, 1);
        st.segCount -= 1;
        return seg;
      }
    }
  }
  return null;
}

function addVideo(st, video) {
  st.videos.set(video.vid, video);
  st.order.push(video.vid);
  return true;
}

function dropVideo(st, vid) {
  const video = st.videos.get(vid);
  if (!video) {
    return null;
  }
  st.videos.delete(vid);
  const at = st.order.indexOf(vid);
  if (at >= 0) {
    st.order.splice(at, 1);
  }
  st.segCount -= video.segs.length;
  return video;
}

function sortedSegments(video) {
  return video.segs.slice().sort((left, right) => {
    if (left.start !== right.start) {
      return left.start - right.start;
    }
    return left.sid - right.sid;
  });
}

module.exports = {
  MAX_VIDEOS, MAX_SEGS, MAX_HISTORY,
  Video, Segment, newStore, getVideo, getSegment, insertSegment,
  removeSegment, addVideo, dropVideo, sortedSegments
};
