#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

const int MAX_DIM = 64;
const int MAX_IMAGES = 64;
const int MAX_ID_LEN = 16;
const int MAX_HISTORY = 4096;

struct Image {
    std::string iid;
    int w;
    int h;
    std::vector<int> pix;

    Image clone() const;
    int offset(int x, int y) const;
    void pixel(int x, int y, int &r, int &g, int &b) const;
    void put(int x, int y, int r, int g, int b);
};

class Store {
public:
    std::map<std::string, Image> images;

    int count() const;
    bool has(const std::string &iid) const;
    Image *get(const std::string &iid);
    bool add(const Image &image);
    bool remove(const std::string &iid);
    std::vector<Image *> allImages();
    std::vector<std::string> ids() const;
};

class History {
private:
    struct Entry {
        std::string iid;
        bool present;
        Image previous;
    };
    std::vector<Entry> entries;

public:
    long long size() const;
    void record(const std::string &iid, const Image *previous);
    int undo(int count, Store &store);
};

struct Stats {
    long long n;
    long long sumR;
    long long sumG;
    long long sumB;
    int avgR;
    int avgG;
    int avgB;
    int avgL;
    int medL;
    int minL;
    int maxL;
    long long check;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseIntStrict(const std::string &token, long long &value);
bool parseArgs(const std::vector<std::string> &tokens, size_t start,
               size_t count, std::vector<long long> &out);
bool validId(const std::string &value);

int clamp(long long value);
long long divTrunc(long long numerator, long long denominator);
int luma(int r, int g, int b);
Stats imageStats(const Image &image);
std::vector<int> histogram(const Image &image);

bool metricSupported(const std::string &name);
int rankValue(const Image &image, const std::string &metric);
std::vector<std::string> topLines(const std::vector<Image *> &images, int k,
                                  const std::string &metric);

std::string mutate(Store &store, History &history,
                   const std::vector<std::string> &tokens);
std::string queryExecute(Store &store, const std::vector<std::string> &tokens);

#endif
