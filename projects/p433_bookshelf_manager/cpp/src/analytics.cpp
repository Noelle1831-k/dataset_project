#include "app.hpp"

std::string analytics_report(Store &store, const std::string &scope) {
    std::vector<Book *> books = collect(store, scope, 0, 10000);
    int count = static_cast<int>(books.size());
    if (count == 0) {
        return "REPORT " + scope + " 0 0 0 0 0 - -";
    }
    int total_pages = 0;
    int total_rating = 0;
    int high = 0;
    for (Book *book : books) {
        total_pages += book->pages;
        total_rating += book->rating;
        if (book->rating >= 80) {
            high += 1;
        }
    }
    std::vector<int> ratings = sorted_ratings(books);
    int median = 0;
    if (count % 2 == 1) {
        median = ratings[static_cast<std::size_t>(count / 2)];
    } else {
        int lower = ratings[static_cast<std::size_t>(count / 2 - 1)];
        int upper = ratings[static_cast<std::size_t>(count / 2)];
        median = (lower + upper) / 2;
    }
    int average = total_rating / count;
    Book *best = top_book(books);
    std::string line = "REPORT " + scope + " " + std::to_string(count) + " ";
    line += std::to_string(total_pages) + " " + std::to_string(average) + " ";
    line += std::to_string(median) + " " + std::to_string(high) + " ";
    line += best->book_id + " " + best->title;
    return line;
}
