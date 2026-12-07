#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Frame {
    int id;
    std::string style;
    int x;
    int y;
    int w;
    int h;
    int border;
    std::string effect;
};

struct Snapshot {
    bool valid;
    std::string style;
    int x;
    int y;
    int w;
    int h;
    int border;
    std::string effect;
};

struct HistoryEntry {
    std::string kind;
    int id;
    Snapshot before;
    Frame removed;
    int index;
};

class Store {
public:
    int canvas_w;
    int canvas_h;
    bool has_canvas;
    std::string bg;
    int next_id;
    std::vector<Frame> frames;
    std::vector<HistoryEntry> history;

    Store();
    void reset_canvas(int width, int height, const std::string &bg_name);
    int index_of(int fid) const;
    Frame *find(int fid);
    bool fits(int x, int y, int w, int h) const;
    Frame *insert(const std::string &style, int x, int y, int w, int h,
                  int border, const std::string &effect);
    Frame remove_at(int idx);
    int capacity() const;
    int count() const;
};

int frame_area(const Frame &frame);
std::string frame_line(const Frame &frame);
Snapshot frame_snapshot(const Frame &frame);
void frame_restore(Frame &frame, const Snapshot &snap);

bool parse_int(const std::string &text, int &value);
bool parse_uint(const std::string &text, int &value);
bool in_range(int value, int low, int high);
bool is_name(const std::string &text, int limit);
bool in_set(const std::string &text, const std::vector<std::string> &allowed);
std::vector<std::string> tokenize(const std::string &line);
bool valid_style(const std::string &text);
bool valid_effect(const std::string &text);
bool valid_sort(const std::string &text);

std::string cmd_create(Store &st, const std::vector<std::string> &tokens);
std::string cmd_frame(Store &st, const std::vector<std::string> &tokens);
std::string cmd_move(Store &st, const std::vector<std::string> &tokens);
std::string cmd_resize(Store &st, const std::vector<std::string> &tokens);
std::string cmd_effect(Store &st, const std::vector<std::string> &tokens);
std::string cmd_delete(Store &st, const std::vector<std::string> &tokens);

std::string cmd_undo(Store &st);

std::vector<std::string> cmd_list(Store &st, const std::vector<std::string> &tokens);

std::vector<Frame> sort_frames(const std::vector<Frame> &frames, const std::string &sortkey);
int key_value(const Frame &frame, const std::string &sortkey);

std::string cmd_stats(Store &st);

std::vector<std::string> dispatch(Store &st, const std::vector<std::string> &tokens);
int run();

#endif
