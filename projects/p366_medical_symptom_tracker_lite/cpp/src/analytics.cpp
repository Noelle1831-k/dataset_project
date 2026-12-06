#include "app.hpp"

using namespace std;

int mean_severity(const int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    long long total = 0;
    for (int i = 0; i < n; i += 1) {
        total += values[i];
    }
    return (int)((total * BASIS) / n);
}

int median_severity(const int *values, int n) {
    if (n <= 0) {
        return 0;
    }
    int sorted[MAX_ENTRIES];
    for (int i = 0; i < n; i += 1) {
        sorted[i] = values[i];
    }
    int i = 1;
    while (i < n) {
        int key = sorted[i];
        int j = i - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            j -= 1;
        }
        sorted[j + 1] = key;
        i += 1;
    }
    if (n % 2 == 1) {
        return sorted[n / 2];
    }
    long long low = sorted[n / 2 - 1];
    long long high = sorted[n / 2];
    return (int)((low + high) / 2);
}

static int total_for_symptom(const App &app, const string &name) {
    int total = 0;
    for (int i = 0; i < (int)app.records.size(); i += 1) {
        if (app.records[i].symptom == name) {
            total += app.records[i].severity;
        }
    }
    return total;
}

string peak_symptom(const App &app) {
    if (app.records.empty()) {
        return "-";
    }
    string best = "-";
    int bestTotal = -1;
    for (int i = 0; i < (int)app.records.size(); i += 1) {
        const string &name = app.records[i].symptom;
        int total = total_for_symptom(app, name);
        if (total > bestTotal) {
            bestTotal = total;
            best = name;
        } else if (total == bestTotal && name < best) {
            best = name;
        }
    }
    return best;
}

void handle_stats(App &app) {
    int count = (int)app.records.size();
    int severities[MAX_ENTRIES];
    long long duration = 0;
    for (int i = 0; i < count; i += 1) {
        severities[i] = app.records[i].severity;
        duration += app.records[i].duration;
    }
    cout << "S count=" << count
         << " symptoms=" << count_symptoms(app)
         << " total=" << duration
         << " mean=" << mean_severity(severities, count)
         << " median=" << median_severity(severities, count)
         << " peak=" << peak_symptom(app) << "\n";
    cout << "END 1" << "\n";
}

void handle_trend(App &app, const vector<string> &toks) {
    const string &selector = toks[1];
    if (!is_selector(selector)) {
        cout << "ERR BAD_SYMPTOM" << "\n";
        return;
    }
    int window = 0;
    if (!parse_range(toks[2], 1, 20, window)) {
        cout << "ERR BAD_WINDOW" << "\n";
        return;
    }
    int picks[MAX_ENTRIES];
    int found = collect_matches(app, selector, picks);
    if (found == 0) {
        cout << "T " << selector << " 0 -1 0" << "\n";
        cout << "END 1" << "\n";
        return;
    }
    Entry ordered[MAX_ENTRIES];
    for (int i = 0; i < found; i += 1) {
        ordered[i] = app.records[picks[i]];
    }
    int i = 1;
    while (i < found) {
        Entry key = ordered[i];
        int j = i - 1;
        while (j >= 0 && (ordered[j].day > key.day ||
               (ordered[j].day == key.day && ordered[j].id > key.id))) {
            ordered[j + 1] = ordered[j];
            j -= 1;
        }
        ordered[j + 1] = key;
        i += 1;
    }
    int width = window;
    if (width > found) {
        width = found;
    }
    long long running = 0;
    for (int a = 0; a < width; a += 1) {
        running += ordered[a].severity;
    }
    long long bestSum = running;
    int bestStart = 0;
    int start = 0;
    while (start + width < found) {
        running -= ordered[start].severity;
        running += ordered[start + width].severity;
        start += 1;
        if (running > bestSum) {
            bestSum = running;
            bestStart = start;
        }
    }
    long long mean = (bestSum * BASIS) / width;
    cout << "T " << selector << " " << found << " "
         << ordered[bestStart].day << " " << mean << "\n";
    cout << "END 1" << "\n";
}
