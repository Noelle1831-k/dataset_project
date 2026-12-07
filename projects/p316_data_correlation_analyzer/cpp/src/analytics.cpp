#include "app.hpp"

using namespace std;

long long isqrt(long long number) {
    if (number <= 0) {
        return 0;
    }
    long long current = number;
    long long nxt = (current + 1) / 2;
    while (nxt < current) {
        current = nxt;
        nxt = (current + number / current) / 2;
    }
    return current;
}

string direction(long long rbp) {
    if (rbp > 0) {
        return "pos";
    }
    if (rbp < 0) {
        return "neg";
    }
    return "zero";
}

string strength(long long rbp) {
    long long magnitude = rbp < 0 ? -rbp : rbp;
    if (magnitude >= 9000) {
        return "strong";
    }
    if (magnitude >= 7000) {
        return "moderate";
    }
    if (magnitude >= 4000) {
        return "weak";
    }
    return "none";
}

pair<long long, int> correlation(const Variable &first, const Variable &second) {
    int n = 0;
    long long sx = 0;
    long long sy = 0;
    long long sxy = 0;
    long long sxx = 0;
    long long syy = 0;
    for (int pos = 0; pos < first.count(); pos += 1) {
        int index = first.samples[pos].index;
        int other = 0;
        bool found = false;
        for (int scan = 0; scan < second.count(); scan += 1) {
            if (second.samples[scan].index == index) {
                other = second.samples[scan].value;
                found = true;
                break;
            }
        }
        if (!found) {
            continue;
        }
        long long x = first.samples[pos].value;
        long long y = other;
        n += 1;
        sx += x;
        sy += y;
        sxy += x * y;
        sxx += x * x;
        syy += y * y;
    }
    if (n < 2) {
        return make_pair(0LL, n);
    }
    long long varx = n * sxx - sx * sx;
    long long vary = n * syy - sy * sy;
    if (varx <= 0 || vary <= 0) {
        return make_pair(0LL, n);
    }
    long long cov = n * sxy - sx * sy;
    long long scale = isqrt(varx) * isqrt(vary);
    if (scale == 0) {
        return make_pair(0LL, n);
    }
    long long magnitude = (cov < 0 ? -cov : cov) * 10000;
    long long rounded = (2 * magnitude + scale) / (2 * scale);
    if (rounded > 10000) {
        rounded = 10000;
    }
    if (cov < 0) {
        rounded = -rounded;
    }
    return make_pair(rounded, n);
}

vector<string> command_corr(Store &store, const vector<string> &args) {
    vector<string> lines;
    if (args.size() != 2) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    if (!is_name(args[0]) || !is_name(args[1])) {
        lines.push_back("ERR NAME");
        return lines;
    }
    Variable *first = store.lookup(args[0]);
    Variable *second = store.lookup(args[1]);
    if (first == nullptr || second == nullptr) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    pair<long long, int> result = correlation(*first, *second);
    if (result.second < 3) {
        lines.push_back("ERR FEW");
        return lines;
    }
    lines.push_back("CORR " + first->name + " " + second->name + " " +
                    to_string(result.first) + " " + to_string(result.second) +
                    " " + direction(result.first) + " " + strength(result.first));
    return lines;
}

vector<string> command_stats(Store &store) {
    vector<Variable> ordered = store.ordered();
    long long pairs = 0;
    long long best_abs = -1;
    bool has_best = false;
    string best_tag;
    long long best_rbp = 0;
    for (int i = 0; i < static_cast<int>(ordered.size()); i += 1) {
        for (int j = i + 1; j < static_cast<int>(ordered.size()); j += 1) {
            pair<long long, int> result = correlation(ordered[i], ordered[j]);
            pairs += result.second;
            if (result.second < 3) {
                continue;
            }
            long long score = result.first < 0 ? -result.first : result.first;
            string tag = ordered[i].name + ":" + ordered[j].name;
            bool better = score > best_abs;
            if (!better && score == best_abs && has_best) {
                better = tag < best_tag;
            }
            if (better) {
                best_abs = score;
                has_best = true;
                best_tag = tag;
                best_rbp = result.first;
            }
        }
    }
    vector<string> lines;
    string head = "STATS vars=" + to_string(store.variables.size()) +
                  " samples=" + to_string(store.total_samples()) +
                  " pairs=" + to_string(pairs);
    if (!has_best) {
        lines.push_back(head + " best=none");
        return lines;
    }
    lines.push_back(head + " best=" + best_tag + ":" + to_string(best_rbp));
    return lines;
}

vector<string> command_matrix(Store &store) {
    vector<Variable> ordered = store.ordered();
    vector<string> lines;
    lines.push_back("MATRIX " + to_string(ordered.size()));
    for (int row = 0; row < static_cast<int>(ordered.size()); row += 1) {
        string line = "MAT " + ordered[row].name;
        for (int col = 0; col < static_cast<int>(ordered.size()); col += 1) {
            pair<long long, int> result = correlation(ordered[row], ordered[col]);
            long long cell = 0;
            if (ordered[row].name == ordered[col].name && result.second >= 3) {
                cell = 10000;
            } else {
                cell = result.first;
            }
            line += " " + to_string(cell);
        }
        lines.push_back(line);
    }
    return lines;
}
