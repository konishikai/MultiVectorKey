#include "MultiKeyVector.h"
#include <stdexcept>

using namespace std;

// ---- Slot ----
Slot::Slot(const Slot& other) { 
    copy_from(other); 
}

Slot& Slot::operator=(const Slot& other) {
    if (this != &other) {
        cleanup();
        copy_from(other);
    }
    return *this;
}

Slot::~Slot() { 
    cleanup(); 
}

void Slot::cleanup() {
    if (type_ == Type::STRING) {
        delete str_val;
    }
}

void Slot::copy_from(const Slot& other) {
    type_ = other.type_;
    if (other.is_int()) {
        int_val = other.int_val;
    } else {
        str_val = new std::string(*other.str_val);
    }
}

int Slot::as_int() const {
    if (!is_int()) throw std::runtime_error("Slot is not an integer");
    return int_val;
}

const std::string& Slot::as_string() const {
    if (!is_string()) throw std::runtime_error("Slot is not a string");
    return *str_val;
}

std::ostream& operator<<(std::ostream& os, const Slot& s) {
    if (s.is_int()) {
        os << s.int_val;
    } else {
        os << *s.str_val;
    }
    return os;
}
