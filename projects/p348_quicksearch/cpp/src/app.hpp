#ifndef QUICKSEARCH_APP_HPP
#define QUICKSEARCH_APP_HPP

#include <cstddef>
#include <cstdio>
#include <string>
#include <vector>

struct Book {
    int id;
    int year;
    int score;
    std::string title;
    std::string author;
    std::string summary;
};

struct Action {
    std::string kind;
    Book book;
    int bookId;
    bool wasRead;
    bool hasBook;
    Action();
};

struct Store {
    std::vector<Book> books;
    std::vector<int> reading;
    std::vector<Action> history;
};

struct Match {
    Book book;
    int relevance;
};

std::string trimText(const std::string &text);
bool tokenizeLine(const std::string &line, std::vector<std::string> &tokens);
bool isAsciiDigits(const std::string &text);
bool parseInteger(const std::string &text, int &value);
bool textField(const std::string &text, int limit, std::string &value);

Book makeBook(int id, int year, int score, const std::string &title,
              const std::string &author, const std::string &summary);
int findIndex(const Store &state, int bookId);
Book *findBook(Store &state, int bookId);
bool addBook(Store &state, const Book &book);
Book removeIndex(Store &state, int index);
bool isReading(const Store &state, int bookId);
bool addReading(Store &state, int bookId);
bool removeReading(Store &state, int bookId);

std::string asciiLower(const std::string &text);
int countOccurrences(const std::string &haystack, const std::string &needle);
int bookRelevance(const Book &book, const std::string &needle);
void sortSearch(std::vector<Match> &matches);
void sortList(std::vector<Book> &books);

std::vector<Match> searchMatches(Store &state, const std::string &term);
std::vector<Book> yearRange(Store &state, int low, int high);

void recordSimple(Store &state, const std::string &kind, int bookId);
void recordBook(Store &state, const std::string &kind, const Book &book, bool wasRead);
int undoActions(Store &state, int count);
void undoCommand(Store &state, const std::vector<std::string> &tokens,
                 std::vector<std::string> &out);

bool addBookCommand(Store &state, const std::vector<std::string> &tokens,
                    std::vector<std::string> &out);
bool updateBookCommand(Store &state, const std::vector<std::string> &tokens,
                       std::vector<std::string> &out);
bool deleteBookCommand(Store &state, const std::vector<std::string> &tokens,
                       std::vector<std::string> &out);
bool readBookCommand(Store &state, const std::vector<std::string> &tokens,
                     std::vector<std::string> &out);
bool dropBookCommand(Store &state, const std::vector<std::string> &tokens,
                     std::vector<std::string> &out);

std::string topAuthor(const Store &state);
std::string formatStats(const Store &state);

#endif
