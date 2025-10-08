#include "book.h"
#include "util.h"
#include <sstream>

Book::Book(const std::string& name, double price, int qty, const std::string& isbn, const std::string& author) : Product("Book", name, price, qty), isbn_(isbn), author_(author) {

}

Book::~Book() {

}

std::set<std::string> Book::keywords() const {
  std::set<std::string> result = parseStringToWords(name_);
  std::set<std::string> authorWords = parseStringToWords(author_);
  result.insert(authorWords.begin(), authorWords.end());
  result.insert(isbn_);
  return result;
}

std::string Book::displayString() const {
  std::ostringstream oss;
  oss << name_ << "\nAuthor: " << author_ << " ISBN: " << isbn_ << "\n" << price_ << " " << qty_ << " left.";
  return oss.str();
}

void Book::dump(std::ostream& os) const {
    os << "Book" << std::endl;
    os << name_ << std::endl;
    os << price_ << std::endl;
    os << qty_ << std::endl;
    os << isbn_ << std::endl;
    os << author_ << std::endl;
}