#include "Category.h"

// Конструктор по умолчанию
Category::Category() : name("Unknown") {}

// Конструктор с параметром
Category::Category(const std::string& name) : name(name) {}

std::string Category::getName() const {
    return name;
}

void Category::setName(const std::string& name) {
    this->name = name;
}