#include "app.hpp"

#include <algorithm>
#include <string>

std::vector<std::string> handleVideo(Store &store, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    std::string action = upperText(args[0]);
    if (action == "NEW") {
        if (args.size() != 4) {
            return {"ERR SYNTAX"};
        }
        const std::string &ident = args[1];
        const std::string &title = args[2];
        long long duration = 0;
        if (!isIdent(ident) || !isTitle(title) || !parseInteger(args[3], 1000, 3600000, duration)) {
            return {"ERR ARG"};
        }
        if (store.findVideo(ident) != nullptr) {
            return {"ERR DUP"};
        }
        if (static_cast<int>(store.videos.size()) >= MAX_VIDEOS) {
            return {"ERR CAPACITY"};
        }
        remember(store);
        store.videos.push_back(Video{ident, title, static_cast<int>(duration), {}});
        return {"OK VIDEO " + ident};
    }
    if (action == "SET") {
        if (args.size() != 4) {
            return {"ERR SYNTAX"};
        }
        const std::string &ident = args[1];
        const std::string &title = args[2];
        long long duration = 0;
        if (!isIdent(ident) || !isTitle(title) || !parseInteger(args[3], 1000, 3600000, duration)) {
            return {"ERR ARG"};
        }
        Video *video = store.findVideo(ident);
        if (video == nullptr) {
            return {"ERR NOTFOUND"};
        }
        if (!video->frames.empty()) {
            int largest = 0;
            for (const Frame &frame : video->frames) {
                if (frame.ts > largest) {
                    largest = frame.ts;
                }
            }
            if (duration <= largest) {
                return {"ERR ARG"};
            }
        }
        remember(store);
        video->title = title;
        video->duration = static_cast<int>(duration);
        return {"OK UPDATE " + ident};
    }
    if (action == "DEL") {
        if (args.size() != 2) {
            return {"ERR SYNTAX"};
        }
        int index = -1;
        for (int i = 0; i < static_cast<int>(store.videos.size()); ++i) {
            if (store.videos[i].ident == args[1]) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            return {"ERR NOTFOUND"};
        }
        remember(store);
        int count = static_cast<int>(store.videos[index].frames.size());
        std::string ident = store.videos[index].ident;
        store.videos.erase(store.videos.begin() + index);
        return {"OK DEL " + ident + " " + std::to_string(count)};
    }
    if (action == "GET") {
        if (args.size() != 2) {
            return {"ERR SYNTAX"};
        }
        Video *video = store.findVideo(args[1]);
        if (video == nullptr) {
            return {"ERR NOTFOUND"};
        }
        int sceneCount = static_cast<int>(buildScenes(*video).size());
        std::string row = "DETAIL " + video->ident + " " + video->title + " "
            + std::to_string(video->duration) + " " + std::to_string(video->frames.size())
            + " " + std::to_string(sceneCount);
        return {row};
    }
    return {"ERR ARG"};
}

std::vector<std::string> handleFrame(Store &store, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    std::string action = upperText(args[0]);
    if (action == "PUT") {
        if (args.size() != 6) {
            return {"ERR SYNTAX"};
        }
        const std::string &ident = args[1];
        long long ts = 0;
        long long bright = 0;
        long long motion = 0;
        long long hue = 0;
        if (!isIdent(ident) || !parseInteger(args[2], 0, 3600000, ts)
            || !parseInteger(args[3], 0, 100, bright)) {
            return {"ERR ARG"};
        }
        if (!parseInteger(args[4], 0, 100, motion) || !parseInteger(args[5], 0, 359, hue)) {
            return {"ERR ARG"};
        }
        Video *video = store.findVideo(ident);
        if (video == nullptr) {
            return {"ERR NOTFOUND"};
        }
        if (ts >= video->duration) {
            return {"ERR ARG"};
        }
        Frame *existing = store.findFrame(*video, static_cast<int>(ts));
        if (existing == nullptr && static_cast<int>(video->frames.size()) >= MAX_FRAMES) {
            return {"ERR CAPACITY"};
        }
        remember(store);
        if (existing != nullptr) {
            existing->brightness = static_cast<int>(bright);
            existing->motion = static_cast<int>(motion);
            existing->hue = static_cast<int>(hue);
        } else {
            video->frames.push_back(Frame{static_cast<int>(ts), static_cast<int>(bright),
                static_cast<int>(motion), static_cast<int>(hue)});
            std::sort(video->frames.begin(), video->frames.end(),
                [](const Frame &a, const Frame &b) { return a.ts < b.ts; });
        }
        int count = static_cast<int>(buildScenes(*video).size());
        return {"OK FRAME " + ident + " " + std::to_string(ts) + " " + std::to_string(count)};
    }
    if (action == "DEL") {
        if (args.size() != 3) {
            return {"ERR SYNTAX"};
        }
        const std::string &ident = args[1];
        long long ts = 0;
        if (!isIdent(ident) || !parseInteger(args[2], 0, 3600000, ts)) {
            return {"ERR ARG"};
        }
        Video *video = store.findVideo(ident);
        if (video == nullptr) {
            return {"ERR NOTFOUND"};
        }
        int index = -1;
        for (int i = 0; i < static_cast<int>(video->frames.size()); ++i) {
            if (video->frames[i].ts == ts) {
                index = i;
                break;
            }
        }
        if (index < 0) {
            return {"ERR NOTFOUND"};
        }
        remember(store);
        video->frames.erase(video->frames.begin() + index);
        int count = static_cast<int>(buildScenes(*video).size());
        return {"OK FRAME DEL " + ident + " " + std::to_string(ts) + " " + std::to_string(count)};
    }
    return {"ERR ARG"};
}
