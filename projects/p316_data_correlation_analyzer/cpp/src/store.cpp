#include "app.hpp"

using namespace std;

int Variable::count() const {
    return static_cast<int>(samples.size());
}

int Variable::find_sample(int index) const {
    for (int pos = 0; pos < count(); pos += 1) {
        if (samples[pos].index == index) {
            return pos;
        }
    }
    return -1;
}

void Variable::sort_samples() {
    int pos = 1;
    while (pos < count()) {
        Sample hold = samples[pos];
        int scan = pos - 1;
        while (scan >= 0 && samples[scan].index > hold.index) {
            samples[scan + 1] = samples[scan];
            scan -= 1;
        }
        samples[scan + 1] = hold;
        pos += 1;
    }
}

bool Variable::put_sample(int index, int value) {
    int pos = find_sample(index);
    if (pos >= 0) {
        samples[pos].value = value;
        return true;
    }
    if (count() >= SAMPLE_CAP) {
        return false;
    }
    Sample fresh;
    fresh.index = index;
    fresh.value = value;
    samples.push_back(fresh);
    sort_samples();
    return true;
}

bool Variable::drop_sample(int index) {
    int pos = find_sample(index);
    if (pos < 0) {
        return false;
    }
    samples.erase(samples.begin() + pos);
    return true;
}

long long Variable::sum_values() const {
    long long total = 0;
    for (int pos = 0; pos < count(); pos += 1) {
        total += samples[pos].value;
    }
    return total;
}

long long Variable::sum_squares() const {
    long long squares = 0;
    for (int pos = 0; pos < count(); pos += 1) {
        long long value = samples[pos].value;
        squares += value * value;
    }
    return squares;
}

int Variable::mean_milli() const {
    int n = count();
    if (n == 0) {
        return 0;
    }
    long long total = sum_values();
    long long magnitude = total < 0 ? -total : total;
    magnitude *= 1000;
    long long rounded = (2 * magnitude + n) / (2 * n);
    if (total < 0) {
        rounded = -rounded;
    }
    return static_cast<int>(rounded);
}

long long Variable::var_num() const {
    long long total = sum_values();
    long long n = count();
    return n * sum_squares() - total * total;
}

Variable *Store::lookup(const string &name) {
    for (int pos = 0; pos < static_cast<int>(variables.size()); pos += 1) {
        if (variables[pos].name == name) {
            return &variables[pos];
        }
    }
    return nullptr;
}

const Variable *Store::lookup(const string &name) const {
    for (int pos = 0; pos < static_cast<int>(variables.size()); pos += 1) {
        if (variables[pos].name == name) {
            return &variables[pos];
        }
    }
    return nullptr;
}

bool Store::create(const string &name, const string &group) {
    if (!is_name(name) || !is_name(group)) {
        return false;
    }
    if (lookup(name) != nullptr) {
        return false;
    }
    Variable fresh;
    fresh.name = name;
    fresh.group = group;
    variables.push_back(fresh);
    return true;
}

vector<Variable> Store::ordered() const {
    vector<Variable> copy = variables;
    for (int pos = 1; pos < static_cast<int>(copy.size()); pos += 1) {
        Variable hold = copy[pos];
        int scan = pos - 1;
        while (scan >= 0 && copy[scan].name > hold.name) {
            copy[scan + 1] = copy[scan];
            scan -= 1;
        }
        copy[scan + 1] = hold;
    }
    return copy;
}

int Store::total_samples() const {
    int total = 0;
    for (int pos = 0; pos < static_cast<int>(variables.size()); pos += 1) {
        total += variables[pos].count();
    }
    return total;
}

Store Store::snapshot() const {
    return *this;
}

void Store::restore(const Store &snapshot) {
    variables = snapshot.variables;
}
