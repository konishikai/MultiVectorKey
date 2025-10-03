#ifndef MULTIKEYVECTOR_H
#define MULTIKEYVECTOR_H

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <utility>

using namespace std;

// ---- Slot ----
class Slot {
public:
    Slot() : type_(Type::INT), int_val(0) {}  // Default constructor
    Slot(int val) : type_(Type::INT), int_val(val) {}
    Slot(const std::string& val) : type_(Type::STRING), str_val(new std::string(val)) {}
    Slot(const Slot& other);
    Slot& operator=(const Slot& other);
    ~Slot();

    bool is_int() const { return type_ == Type::INT; }
    bool is_string() const { return type_ == Type::STRING; }

    int as_int() const;
    const std::string& as_string() const;

    friend std::ostream& operator<<(std::ostream& os, const Slot& s);

private:
    enum class Type { INT, STRING } type_;
    union {
        int int_val;
        std::string* str_val;
    };
    void cleanup();
    void copy_from(const Slot& other);
};

// ---- MultiKeyVector ----
class MultiKeyVector : public std::vector<Slot> {
public:
    explicit MultiKeyVector(size_t initial_capacity = 0) {
        reserve(initial_capacity);
    }

    // Modifiers - overload for int and string
    void push_back(int val) { 
        std::vector<Slot>::push_back(Slot(val)); 
    }
    
    void push_back(const std::string& val) { 
        std::vector<Slot>::push_back(Slot(val)); 
    }

    void emplace_back(int val) { 
        std::vector<Slot>::emplace_back(val); 
    }
    
    void emplace_back(const std::string& val) { 
        std::vector<Slot>::emplace_back(val); 
    }

    iterator insert(iterator pos, int val) {
        return std::vector<Slot>::insert(pos, Slot(val));
    }

    iterator insert(iterator pos, const std::string& val) {
        return std::vector<Slot>::insert(pos, Slot(val));
    }

    // Element access - using different method names to avoid ambiguity
    Slot& at(size_t index) { 
        return std::vector<Slot>::at(index); 
    }
    
    const Slot& at(size_t index) const { 
        return std::vector<Slot>::at(index); 
    }

    // Indexing operators
    Slot& operator[](size_t index) { 
        return std::vector<Slot>::operator[](index); 
    }
    
    const Slot& operator[](size_t index) const { 
        return std::vector<Slot>::operator[](index); 
    }
    
    // String key access - use explicit method to avoid ambiguity
    Slot& get(const std::string& key) {
        for (auto& slot : *this) {
            if (slot.is_string() && slot.as_string() == key) {
                return slot;
            }
        }
        throw std::out_of_range("Key not found: " + key);
    }
    
    const Slot& get(const std::string& key) const {
        for (const auto& slot : *this) {
            if (slot.is_string() && slot.as_string() == key) {
                return slot;
            }
        }
        throw std::out_of_range("Key not found: " + key);
    }

    // Conversion operators
    operator int() const { 
        if (this->empty()) {
            throw std::runtime_error("MultiKeyVector is empty");
        }
        return this->at(0).as_int(); 
    }
    
    operator std::string() const { 
        if (this->empty()) {
            throw std::runtime_error("MultiKeyVector is empty");
        }
        return this->at(0).as_string(); 
    }
};

#endif
