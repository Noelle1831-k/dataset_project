#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

inline constexpr int MAX_VIDEOS = 32;
inline constexpr int MAX_FRAMES = 256;
inline constexpr int MAX_HISTORY = 16;
inline constexpr int BRIGHT_DELTA = 18;
inline constexpr int MOTION_SPIKE = 60;
inline constexpr int HUE_DELTA = 45;

struct Frame {
    int ts;
    int brightness;
    int motion;
    int hue;
};

struct Video {
    std::string ident;
    std::string title;
    int duration;
    std::vector<Frame> frames;
};

struct Scene {
    int start;
    int end;
    int count;
    int avgBrightness;
    int peakMotion;
    int avgHue;
    int span() const;
};

struct Snapshot {
    std::vector<Video> videos;
};

struct Store {
    std::vector<Video> videos;
    std::vector<Snapshot> history;
    Video *findVideo(const std::string &ident);
    const Video *findVideo(const std::string &ident) const;
    Frame *findFrame(Video &video, int ts);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

std::vector<std::string> tokenize(const std::string &line);
bool isIdent(const std::string &text);
bool isTitle(const std::string &text);
bool parseInteger(const std::string &text, long long low, long long high, long long &value);
std::string upperText(std::string text);

int hueDistance(int a, int b);
std::vector<Scene> buildScenes(const Video &video);

void remember(Store &store);
void clearHistory(Store &store);
std::vector<std::string> handleUndo(Store &store, const std::vector<std::string> &args);

std::vector<std::string> handleVideo(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleFrame(Store &store, const std::vector<std::string> &args);

int sceneValue(const Scene &scene, const std::string &metric);
std::vector<std::string> handleScene(Store &store, const std::vector<std::string> &args);
std::vector<std::string> handleQuery(Store &store, const std::vector<std::string> &args);

int videoMetric(const Video &video, const std::string &metric);
std::vector<std::string> handleTop(Store &store, const std::vector<std::string> &args);

int medianValue(std::vector<int> values);
std::string summaryRow(const std::string &label, const std::vector<const Video *> &videos);
std::vector<std::string> handleStats(Store &store, const std::vector<std::string> &args);

#endif
