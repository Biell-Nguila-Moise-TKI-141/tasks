#include "SaleItem.h"

#include <stdexcept>

namespace miit::pharmacy
{
    // Инициализация статического счётчика идентификаторов.
    // Значение 1 означает, что первый автоматически созданный товар получит ID = 1.
    int SaleItem::nextId = 1;

    SaleItem::SaleItem(const std::string& name, const double price, const int id)
        : id(id), name(name), price(price)
    {
        // Название товара должно быть задано, иначе объект нельзя корректно идентифицировать.
        if (name.empty())
        {
            throw std::invalid_argument("Название товара не может быть пустым.");
        }

        // Цена не может быть отрицательной.
        if (price < 0.0)
        {
            throw std::invalid_argument("Цена товара не может быть отрицательной.");
        }

        // Отрицательный идентификатор недопустим; ноль зарезервирован для автогенерации.
        if (id < 0)
        {
            throw std::invalid_argument("Идентификатор товара не может быть отрицательным.");
        }

        // Если идентификатор не задан явно, назначаем следующий доступный ID.
        if (this->id == 0)
        {
            this->id = nextId;
            ++nextId;
        }
        else
        {
            // При явном задании ID поддерживаем счётчик, чтобы избежать коллизий при автогенерации.
            if (this->id >= nextId)
            {
                nextId = this->id + 1;
            }
        }
    }

    int SaleItem::getId() const noexcept
    {
        return id;
    }

    const std::string& SaleItem::getName() const noexcept
    {
        return name;
    }

    double SaleItem::getPrice() const noexcept
    {
        return price;
    }
}
