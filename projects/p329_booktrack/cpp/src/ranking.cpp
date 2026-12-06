#include "app.hpp"

using namespace std;

bool is_better(const Book &left, const Book &right) {
    if (left.progress_bps() != right.progress_bps()) {
        return left.progress_bps() > right.progress_bps();
    }
    if (left.priority != right.priority) {
        return left.priority > right.priority;
    }
    return left.id < right.id;
}

vector<string> rank_books(const vector<Book> &books, int limit) {
    vector<Book> ordered = books;
    sort(ordered.begin(), ordered.end(), is_better);
    vector<string> lines;
    int position = 1;
    for (const Book &book : ordered) {
        if (position > limit) {
            break;
        }
        lines.push_back("RANK " + to_string(position) + " " + book.id + " " +
                        to_string(book.progress_bps()) + " " +
                        to_string(book.priority));
        position += 1;
    }
    return lines;
}
