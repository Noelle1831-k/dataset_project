#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_BOOKS = 1024;
const int MAX_SHELVES = 64;
const int MAX_HISTORY = 64;

struct Shelf {
    std::string name;
    int capacity;
    bool active;
};

struct Book {
    std::string book_id;
    std::string shelf;
    int rating;
    int pages;
    std::string title;
    bool active;
};

struct Store {
    std::vector<Shelf> shelves;
    std::vector<Book> books;

    Store clone() const;
    void restore(const Store &snapshot);
    int active_book_count() const;
    int shelf_count(const std::string &name) const;
    Shelf *find_shelf(const std::string &name);
    Book *find_book(const std::string &book_id);
};

class History {
public:
    std::vector<Store> states;
    void record(const Store &current);
    bool undo(Store &current);
    int depth() const;
    void clear();
};

std::vector<std::string> split_words(const std::string &line);
int parse_uint(const std::string &text, int low, int high, bool &ok);
bool valid_name(const std::string &text);
std::string join_from(const std::vector<std::string> &tokens, int start);

std::string create_shelf(Store &store, History &history,
                         const std::vector<std::string> &tokens);
std::string add_book(Store &store, History &history,
                     const std::vector<std::string> &tokens);
std::string update_book(Store &store, History &history,
                        const std::vector<std::string> &tokens);
std::string remove_book(Store &store, History &history,
                        const std::vector<std::string> &tokens);

std::vector<Book *> collect(Store &store, const std::string &scope,
                            int min_rating, int max_pages);
std::vector<std::string> render(const std::vector<Book *> &books);

void sort_books(std::vector<Book *> &books);
Book *top_book(const std::vector<Book *> &books);
std::vector<int> sorted_ratings(const std::vector<Book *> &books);

std::string analytics_report(Store &store, const std::string &scope);
bool handle_command(Store &store, History &history, const std::string &line,
                    std::vector<std::string> &output);

#endif
