#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Image {
    int image_id;
    std::string fmt;
    int src_w;
    int src_h;
    int box_w;
    int box_h;
    std::string mode;
    std::string algo;
    std::string status;
    int out_w;
    int out_h;
    long long out_bytes;
    long long saved;
};

struct Snapshot {
    std::map<int, Image> images;
    std::string label;
};

struct State {
    std::map<int, Image> images;
    std::vector<Snapshot> history;
};

struct ParsedCommand {
    std::string command;
    std::vector<std::string> args;
};

class CliError : public std::exception {
public:
    explicit CliError(const std::string &value) : code(value) {}
    const char *what() const noexcept override { return code.c_str(); }
    std::string code;
};

long long parseInteger(const std::string &token);
int parseId(const std::string &token);
int parseDimension(const std::string &token);
std::string parseFormat(const std::string &token);
std::string parseMode(const std::string &token);
std::string parseAlgo(const std::string &token);
ParsedCommand parseCommand(const std::string &line);
bool isMutation(const std::string &command);

Image createImage(int image_id, const std::string &fmt, int src_w, int src_h,
                  int box_w, int box_h, int out_w, int out_h);
long long sourceBytes(const Image &item);
long long estimateBytes(const Image &item);
Image *findImage(State &state, int image_id);

std::pair<int, int> planDimensions(int src_w, int src_h, int box_w,
                                   int box_h, const std::string &mode);
std::string applyMutation(State &state, const std::string &command,
                          const std::vector<std::string> &args);

std::map<int, Image> snapshotImages(const State &state);
void recordHistory(State &state, const std::string &label,
                   std::map<int, Image> saved_images);
std::string undoHistory(State &state);
int historyDepth(const State &state);

std::vector<Image> filterImages(const State &state, const std::string &status);
std::vector<std::string> listLines(const State &state, const std::string &status);
std::string formatItem(const Image &item);

std::vector<Image> doneRows(const State &state);
std::vector<std::string> rankLines(const State &state, long long limit);
std::pair<int, long long> bestSaved(const State &state);

std::string statsLine(const State &state);
long long averagePixels(const State &state);
std::string savingBand(const State &state);
