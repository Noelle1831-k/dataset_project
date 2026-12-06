#include "app.hpp"

using namespace std;

long long median_total(vector<int> values) {
    sort(values.begin(), values.end());
    size_t count = values.size();
    if (count == 0) {
        return 0;
    }
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (static_cast<long long>(values[middle - 1]) + values[middle]) / 2;
}

pair<string, long long> recommendation(const vector<Book> &books) {
    map<string, long long> scores;
    for (const Book &book : books) {
        long long score = static_cast<long long>(book.pages_read) * 2 +
                          book.priority + 10;
        if (book.status() == 2) {
            score += 300;
        } else if (book.status() == 1) {
            score += 120;
        }
        scores[book.genre] += score;
    }
    string best_genre = "NONE";
    long long best_score = 0;
    for (const auto &entry : scores) {
        if (entry.second > best_score) {
            best_genre = entry.first;
            best_score = entry.second;
        }
    }
    return make_pair(best_genre, best_score);
}

vector<string> run_stats(Store &store, History &history,
                         const vector<string> &tokens) {
    if (tokens.size() == 3 && tokens[1] == "GOAL") {
        set_goal(store, history, vector<string>{tokens[1], tokens[2]});
    } else if (tokens.size() == 3 && tokens[1] == "goal") {
        set_goal(store, history, vector<string>{tokens[1], tokens[2]});
    } else if (tokens.size() != 1) {
        throw ParseError("ERR SYNTAX");
    }
    long long counts[3] = {0, 0, 0};
    long long pages_read = 0;
    long long pages_total = 0;
    vector<int> totals;
    for (const Book &book : store.books) {
        counts[book.status()] += 1;
        pages_read += book.pages_read;
        pages_total += book.total;
        totals.push_back(book.total);
    }
    long long completion = pages_total == 0 ? 0 : (pages_read * 10000) / pages_total;
    long long goal_bps = store.goal == 0 ? 0 : (pages_read * 10000) / store.goal;
    long long count = static_cast<long long>(store.books.size());
    long long avg_total = count == 0 ? 0 : pages_total / count;
    long long avg_progress = count == 0 ? 0 : pages_read / count;
    long long median = median_total(totals);
    pair<string, long long> best = recommendation(store.books);
    string first = "STATS books=" + to_string(count) + " unread=" +
                   to_string(counts[0]) + " reading=" + to_string(counts[1]) +
                   " read=" + to_string(counts[2]) + " pages_read=" +
                   to_string(pages_read) + " pages_total=" +
                   to_string(pages_total) + " completion_bps=" +
                   to_string(completion) + " goal=" + to_string(store.goal) +
                   " goal_bps=" + to_string(goal_bps);
    string second = "METRIC avg_total=" + to_string(avg_total) +
                    " median_total=" + to_string(median) +
                    " avg_progress=" + to_string(avg_progress);
    string third = "RECOMMEND genre=" + best.first + " score=" +
                   to_string(best.second);
    return vector<string>{first, second, third};
}
