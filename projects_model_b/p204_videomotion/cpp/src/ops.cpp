#include "common.hpp"

using namespace std;

namespace engine {

Engine::Engine(Registry& registry, Journal& journal) : registry_(registry), journal_(journal) {}

Clip& Engine::requireClip(const std::string& rawId) {
    string clipId = parseId(rawId);
    Clip* clip = registry_.find(clipId);
    if (clip == nullptr) {
        throw ParseError("NO_CLIP", clipId);
    }
    return *clip;
}

std::pair<i64, i64> Engine::windowFor(const Clip& clip, const std::map<std::string, std::string>& args) {
    map<string, string>::const_iterator startIt = args.find("start");
    map<string, string>::const_iterator endIt = args.find("end");
    string startText = startIt == args.end() ? "0" : startIt->second;
    string endText = endIt == args.end() ? to_string(clip.frames - 1) : endIt->second;
    i64 start = parseIntStrict(startText, 0, clip.frames - 1);
    i64 end = parseIntStrict(endText, 0, clip.frames - 1);
    if (start > end) {
        throw ParseError("RANGE", to_string(start) + ":" + to_string(end));
    }
    return make_pair(start, end);
}

std::vector<std::string> Engine::add(const Tokens& tokens) {
    map<string, string> args = decodeArgs(tokens, {"id", "frames", "duration_ms"});
    string clipId = parseId(args.at("id"));
    i64 frames = parseIntStrict(args.at("frames"), 1, kMaxFrames);
    i64 duration = parseIntStrict(args.at("duration_ms"), 0, kMaxDurationMs);
    if (registry_.find(clipId) != nullptr) {
        throw ParseError("DUP_ID", clipId);
    }
    registry_.add(buildClip(clipId, frames, duration));
    journal_.recordAdd(clipId);
    return {"OK ADD " + clipId + " frames=" + to_string(frames)};
}

std::vector<std::string> Engine::mark(const Tokens& tokens) {
    map<string, string> args = decodeArgs(tokens, {"clip", "frame", "bps"});
    Clip& clip = requireClip(args.at("clip"));
    i64 frame = parseIntStrict(args.at("frame"), 0, clip.frames - 1);
    i64 bps = parseIntStrict(args.at("bps"), 0, kMaxBps);
    MarkResult previous = clip.applyMark(frame, bps);
    journal_.recordMark(clip.id, frame, previous);
    registry_.note("marks");
    return {"OK MARK " + clip.id + " frame=" + to_string(frame) + " bps=" + to_string(bps)};
}

std::vector<std::string> Engine::track(const Tokens& tokens) {
    map<string, string> args = decodeArgs(tokens, {"clip", "start", "end"});
    Clip& clip = requireClip(args.at("clip"));
    pair<i64, i64> window = windowFor(clip, args);
    TrackStats stats = trackWindow(clip, window.first, window.second);
    ostringstream line;
    line << "OK TRACK " << clip.id << " start=" << window.first << " end=" << window.second
         << " count=" << stats.count << " mean=" << stats.mean << " peak=" << stats.peak
         << " peak_bps=" << stats.peakBps << " span=" << stats.span;
    return {line.str()};
}

std::vector<std::string> Engine::filter(const Tokens& tokens) {
    map<string, string> args = decodeArgs(tokens, {"clip", "min_bps"}, {"start", "end"});
    Clip& clip = requireClip(args.at("clip"));
    pair<i64, i64> window = windowFor(clip, args);
    i64 threshold = parseIntStrict(args.at("min_bps"), 0, kMaxBps);
    Samples rows = filterFrames(clip, threshold, window.first, window.second);
    return renderFrameLines(clip.id, rows);
}

std::vector<std::string> Engine::leaderboard(const Tokens& tokens) {
    map<string, string> args = decodeArgs(tokens, {"clip", "k"});
    Clip& clip = requireClip(args.at("clip"));
    i64 k = parseIntStrict(args.at("k"), 1, kMaxLeaderboardK);
    return rankLines(clip, k);
}

std::vector<std::string> Engine::report(const Tokens& tokens) {
    map<string, string> args = decodeArgs(tokens, {"clip"});
    Clip& clip = requireClip(args.at("clip"));
    return renderReport(clip);
}

std::vector<std::string> Engine::rollback(const Tokens& tokens) {
    decodeArgs(tokens, {});
    if (journal_.empty()) {
        throw ParseError("EMPTY_JOURNAL");
    }
    journal_.replayLast(registry_);
    return {"OK ROLLBACK depth=" + to_string(journal_.depth())};
}

std::vector<std::string> Engine::dispatch(const std::string& verb, const Tokens& tokens) {
    if (verb == "ADD") {
        return add(tokens);
    }
    if (verb == "MARK") {
        return mark(tokens);
    }
    if (verb == "TRACK") {
        return track(tokens);
    }
    if (verb == "FILTER") {
        return filter(tokens);
    }
    if (verb == "LEADERBOARD") {
        return leaderboard(tokens);
    }
    if (verb == "REPORT") {
        return report(tokens);
    }
    if (verb == "ROLLBACK") {
        return rollback(tokens);
    }
    throw ParseError("UNKNOWN_CMD");
}

}  // namespace engine
