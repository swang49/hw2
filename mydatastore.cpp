#include "mydatastore.h"
#include <iostream>
#include <algorithm>

MyDataStore::MyDataStore() {}

MyDataStore::~MyDataStore() {
    for(auto p : products_) delete p;
    products_.clear();
    for(auto& pair : users_) delete pair.second;
    users_.clear();
    carts_.clear();
}

void MyDataStore::addProduct(Product* p) {
    products_.push_back(p);
}

void MyDataStore::addUser(User* u) {
    std::string uname = convToLower(u->getName());
    users_[uname] = u;
}

std::vector<Product*> MyDataStore::search(std::vector<std::string>& terms, int type) {
    std::vector<Product*> results;
    if(terms.empty()) return results;

    std::vector<std::string> lowerTerms;
    for(const std::string& t : terms) lowerTerms.push_back(convToLower(t));

    for(Product* p : products_) {
        std::set<std::string> kw = p->keywords();
        bool match = false;

        if(type == 0) {
            match = true;
            for(const std::string& t : lowerTerms) {
                if(kw.find(t) == kw.end()) {
                    match = false;
                    break;
                }
            }
        } else {
            for(const std::string& t : lowerTerms) {
                if(kw.find(t) != kw.end()) {
                    match = true;
                    break;
                }
            }
        }

        if(match) results.push_back(p);
    }

    return results;
}

void MyDataStore::dump(std::ostream& ofile) {
    ofile << "<Products>" << std::endl;
    for(Product* p : products_) {
        p->dump(ofile);  // just writes the lines, not extra tags
    }
    ofile << "</Products>" << std::endl;

    ofile << "<Users>" << std::endl;
    for(auto& pair : users_) {
        pair.second->dump(ofile); // same here
    }
    ofile << "</Users>" << std::endl;
}

void MyDataStore::addToCart(const std::string& username, Product* p) {
    std::string uname = convToLower(username);
    if(users_.find(uname) == users_.end()) return;
    carts_[uname].push_back(p);
}

void MyDataStore::viewCart(const std::string& username) const {
    std::string uname = convToLower(username);
    auto it = carts_.find(uname);
    if(it == carts_.end() || it->second.empty()) {
        std::cout << "Cart is empty." << std::endl;
        return;
    }

    int i = 1;
    for(Product* p : it->second) {
        std::cout << "Item " << i << ": " << p->displayString() << std::endl << std::endl;
        i++;
    }
}

void MyDataStore::buyCart(const std::string& username) {
    std::string uname = convToLower(username);
    auto itUser = users_.find(uname);
    if(itUser == users_.end()) return;

    User* u = itUser->second;
    auto itCart = carts_.find(uname);
    if(itCart == carts_.end() || itCart->second.empty()) return;

    std::vector<Product*> remainingItems;
    for(Product* p : itCart->second) {
        if(u->getBalance() >= p->getPrice() && p->getQty() > 0) {
            u->deductAmount(p->getPrice());
            p->subtractQty(1);
        } else {
            remainingItems.push_back(p);
        }
    }
    itCart->second = remainingItems;
}