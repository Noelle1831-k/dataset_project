#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

const int MAX_IMAGES = 256;
const int MAX_FRAMES = 64;
const int MAX_PLACEMENTS = 256;
const int UNDO_DEPTH = 64;
const int MAX_ID = 1000000;

struct Image {
    int w;
    int h;
};

struct Frame {
    int border;
};

struct Placement {
    int pid;
    int iid;
    int fid;
    int x;
    int y;
    int w;
    int h;
};

struct State {
    int canvas_w;
    int canvas_h;
    std::map<int, Image> images;
    std::map<int, Frame> frames;
    std::map<int, Placement> places;

    State();
    bool has_canvas() const;
    long long area() const;
    State clone() const;
    void restore(const State &snap);
};

class History {
public:
    explicit History(int depth = UNDO_DEPTH);

    void push(const State &state);
    const State *last() const;
    bool pop();
    int size() const;
    bool empty() const;

private:
    int depth_;
    std::vector<State> stack_;
};

int area_of(const Placement &place);
int matte_of(const Placement &place, int border);
int border_of(const State &state, int fid);

std::string ok_result();
std::string fail_result(const std::string &code);
bool fits(const State &state, int x, int y, int w, int h);

std::string cmd_canvas(State &state, History &hist,
                       const std::vector<std::string> &args);
std::string cmd_image(State &state, History &hist,
                      const std::vector<std::string> &args);
std::string cmd_frame(State &state, History &hist,
                      const std::vector<std::string> &args);
std::string cmd_place(State &state, History &hist,
                      const std::vector<std::string> &args);
std::string cmd_geom(State &state, History &hist,
                     const std::vector<std::string> &args);
std::string cmd_drop(State &state, History &hist,
                     const std::vector<std::string> &args);
std::string cmd_undo(State &state, History &hist,
                     const std::vector<std::string> &args);

std::string cmd_list(const State &state, const std::vector<std::string> &args);
std::string cmd_rank(const State &state, const std::vector<std::string> &args);
std::string cmd_stats(const State &state, const std::vector<std::string> &args);

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &token, int &out);
bool int_args(const std::vector<std::string> &args, std::size_t count,
              std::vector<int> &out);

#endif
