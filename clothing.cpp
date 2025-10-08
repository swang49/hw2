#include "clothing.h"
#include "util.h"
#include <sstream>

Clothing::Clothing(const std::string& name, double price, int qty, const std::string& size, const std::string& brand) : Product("Clothing", name, price, qty), size_(size), brand_(brand) {

}

Clothing::~Clothing()
{

}

std::set<std::string> Clothing::keywords() const {
  std::set<std::string> keys = parseStringToWords(convToLower(name_));
  std::set<std::string> brandWords = parseStringToWords(convToLower(brand_));
  keys = setUnion(keys, brandWords);
  return keys;
}

std::string Clothing::displayString() const {
  std::ostringstream oss;
  oss << name_ << "\nSize: " << size_ << " Brand: " << brand_ << "\n" << price_ << " " << qty_ << " left.";
  return oss.str();
} 

void Clothing::dump(std::ostream& os) const {
    os << "Clothing" << std::endl;
    os << name_ << std::endl;
    os << price_ << std::endl;
    os << qty_ << std::endl;
    os << size_ << std::endl;
    os << brand_ << std::endl;
}