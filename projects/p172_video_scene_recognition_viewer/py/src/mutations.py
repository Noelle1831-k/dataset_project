"""Video and frame create/update/delete transitions."""

from parser import parse_int, is_ident, is_title
from store import Frame, Video, MAX_VIDEOS, MAX_FRAMES, build_scenes
from history import remember

def handle_video(store, args):
    if not args:
        return ["ERR SYNTAX"]
    action = args[0].upper()
    if action == "NEW":
        if len(args) != 4:
            return ["ERR SYNTAX"]
        ident, title = args[1], args[2]
        duration = parse_int(args[3], 1000, 3600000)
        if not is_ident(ident) or not is_title(title):
            return ["ERR ARG"]
        if duration is None:
            return ["ERR ARG"]
        if store.find_video(ident) is not None:
            return ["ERR DUP"]
        if len(store.videos) >= MAX_VIDEOS:
            return ["ERR CAPACITY"]
        remember(store)
        store.videos.append(Video(ident, title, duration))
        return ["OK VIDEO " + ident]
    if action == "SET":
        if len(args) != 4:
            return ["ERR SYNTAX"]
        ident, title = args[1], args[2]
        duration = parse_int(args[3], 1000, 3600000)
        if not is_ident(ident) or not is_title(title) or duration is None:
            return ["ERR ARG"]
        video = store.find_video(ident)
        if video is None:
            return ["ERR NOTFOUND"]
        if video.frames:
            largest = max(frame.ts for frame in video.frames)
            if duration <= largest:
                return ["ERR ARG"]
        remember(store)
        video.title = title
        video.duration = duration
        return ["OK UPDATE " + ident]
    if action == "DEL":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        video = store.find_video(args[1])
        if video is None:
            return ["ERR NOTFOUND"]
        remember(store)
        count = len(video.frames)
        store.videos.remove(video)
        return ["OK DEL " + video.ident + " " + str(count)]
    if action == "GET":
        if len(args) != 2:
            return ["ERR SYNTAX"]
        video = store.find_video(args[1])
        if video is None:
            return ["ERR NOTFOUND"]
        scenes = build_scenes(video)
        row = "DETAIL " + video.ident + " " + video.title + " " + str(video.duration)
        row += " " + str(len(video.frames)) + " " + str(len(scenes))
        return [row]
    return ["ERR ARG"]

def handle_frame(store, args):
    if not args:
        return ["ERR SYNTAX"]
    action = args[0].upper()
    if action == "PUT":
        if len(args) != 6:
            return ["ERR SYNTAX"]
        ident = args[1]
        ts = parse_int(args[2], 0, 3600000)
        bright = parse_int(args[3], 0, 100)
        motion = parse_int(args[4], 0, 100)
        hue = parse_int(args[5], 0, 359)
        if not is_ident(ident) or ts is None or bright is None:
            return ["ERR ARG"]
        if motion is None or hue is None:
            return ["ERR ARG"]
        video = store.find_video(ident)
        if video is None:
            return ["ERR NOTFOUND"]
        if ts >= video.duration:
            return ["ERR ARG"]
        existing = store.find_frame(video, ts)
        if existing is None and len(video.frames) >= MAX_FRAMES:
            return ["ERR CAPACITY"]
        remember(store)
        if existing is not None:
            existing.brightness = bright
            existing.motion = motion
            existing.hue = hue
        else:
            video.frames.append(Frame(ts, bright, motion, hue))
            video.frames.sort(key=lambda frame: frame.ts)
        count = len(build_scenes(video))
        return ["OK FRAME " + ident + " " + str(ts) + " " + str(count)]
    if action == "DEL":
        if len(args) != 3:
            return ["ERR SYNTAX"]
        ident = args[1]
        ts = parse_int(args[2], 0, 3600000)
        if not is_ident(ident) or ts is None:
            return ["ERR ARG"]
        video = store.find_video(ident)
        if video is None:
            return ["ERR NOTFOUND"]
        frame = store.find_frame(video, ts)
        if frame is None:
            return ["ERR NOTFOUND"]
        remember(store)
        video.frames.remove(frame)
        count = len(build_scenes(video))
        return ["OK FRAME DEL " + ident + " " + str(ts) + " " + str(count)]
    return ["ERR ARG"]
