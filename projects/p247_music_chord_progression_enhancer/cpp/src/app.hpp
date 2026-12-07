#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

enum AppLimits {
    MAX_PROGS = 64,
    MAX_CHORDS = 32,
    BASS_MAX = 3,
    MAX_ID_LEN = 16,
    MAX_HISTORY = 4096
};

enum CadenceScore {
    CADENCE_AUTHENTIC = 100,
    CADENCE_PLAGAL = 60,
    CADENCE_DECEPTIVE = 35
};

struct Chord {
    int deg;
    bool minor;
    int ext;
    int bass;
};

struct Prog {
    std::string id;
    std::string key;
    std::string mode;
    std::vector<Chord> chords;
};

struct HistEntry {
    std::string kind;
    std::string id;
    std::vector<Chord> chords;
};

struct Store {
    std::map<std::string, Prog> progs;
    int count() const;
    bool exists(const std::string &pid) const;
    Prog *get(const std::string &pid);
    bool create(const std::string &pid, const std::string &key,
                const std::string &mode, const std::vector<Chord> &chords);
    bool setChords(const std::string &pid, const std::vector<Chord> &chords);
    bool remove(const std::string &pid);
    std::vector<std::string> ids() const;
    int totalChords() const;
    int longest() const;
};

struct History {
    std::vector<HistEntry> stack;
    int depth() const;
    void clear();
    void recordLoad(const std::string &pid);
    void recordEdit(const std::string &pid, const std::vector<Chord> &chords);
    std::string undo(Store &store);
};

bool parseInteger(const std::string &tok, int &out);
bool validId(const std::string &tok);
std::string lowerRoman(const std::string &text);
bool parseKey(const std::string &tok, std::string &out);
bool parseMode(const std::string &tok, std::string &out);
bool parseChord(const std::string &tok, Chord &out);
std::string renderChord(const Chord &ch);
bool splitChords(const std::string &tok, std::vector<Chord> &out);
int extWeight(int ext);

const int *baseTable(const std::string &mode);
bool diatonicMinor(const std::string &mode, int deg);
std::string funcClass(int deg);
int chordTension(const Chord &ch, const std::string &mode);
int progressionTension(const Prog &prog);

std::vector<std::string> opLoad(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> opAdd(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> opSet(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> opDel(Store &store, History &hist, const std::vector<std::string> &args);
std::vector<std::string> opShow(Store &store, const std::vector<std::string> &args);
std::vector<std::string> opSuggest(Store &store, const std::vector<std::string> &args);
std::vector<std::string> opRank(Store &store, const std::vector<std::string> &args);

int cadenceBonus(const std::vector<Chord> &chords);
int uniqueDegrees(const std::vector<Chord> &chords);
void funcCounts(const std::vector<Chord> &chords, int *out);
int progressionScore(const Prog &prog);
std::vector<std::string> opAnalyze(Store &store, const std::vector<std::string> &args);
std::vector<std::string> opStats(Store &store, const std::vector<std::string> &args);

std::vector<std::string> splitTokens(const std::string &line);
std::string trimLine(const std::string &line);
int dispatch(Store &store, History &hist, const std::vector<std::string> &toks,
             std::vector<std::string> &out);

#endif
