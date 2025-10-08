#include "movie.h"
#include "util.h"
#include <sstream>

Movie::Movie(const std::string& name, double price, int qty, const std::string& genre, const std::string& rating) : Product("Movie", name, price, qty), genre_(genre), rating_(rating) {

}

Movie::~Movie()
{

}

std::set<std::string> Movie::keywords() const {
  std::set<std::string> keys = parseStringToWords(convToLower(name_));
  std::set<std::string> genreWords = parseStringToWords(convToLower(genre_));
  keys = setUnion(keys, genreWords);
  return keys;
}

std::string Movie::displayString() const {
  std::ostringstream oss;
  oss << name_ << "\nGenre: " << genre_ << " Rating: " << rating_ << "\n" << price_ << " " << qty_ << " left.";
  return oss.str();
}

void Movie::dump(std::ostream& os) const {
    os << "Movie" << std::endl;
    os << name_ << std::endl;
    os << price_ << std::endl;
    os << qty_ << std::endl;
    os << genre_ << std::endl;
    os << rating_ << std::endl;
}