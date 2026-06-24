#ifndef CATEGORY_H
#define CATEGORY_H

#include <string>

// Класс категории расхода
class Category {
private:
    std::string name; // Название категории

public:
    Category();
    Category(const std::string& name);

    std::string getName() const;
    void setName(const std::string& name);
};

#endif