#include <iostream>
#include <string>
#include "HashMap.h"

using namespace std;

int main() {
    HashMap<string, string> phone_book;

    phone_book.insert("Alice Smith",    "05551234");
    phone_book.insert("Bob Jones",      "05555678");
    phone_book.insert("Charlie Brown",  "05559876");
    phone_book.insert("Diana Prince",  "05554321");
    phone_book.insert("Evan Wright",    "05550000");

    phone_book.print();

    return 0;
}
