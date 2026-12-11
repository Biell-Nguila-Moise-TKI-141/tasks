#include "HealthProduct.h"

#include <sstream>
#include <stdexcept>

namespace miit::pharmacy
{
    HealthProduct::HealthProduct()
        : SaleItem("Без названия", 0.0),
          volume(""),
          purpose("")
    {
        // Конструктор по умолчанию создаёт объект с безопасными пустыми значениями.
    }

    HealthProduct::HealthProduct(const std::string& name,
                                 const double price,
                                 const std::string& volume,
                                 const std::string& purpose,
                                 const int id)
        : SaleItem(name, price, id),
          volume(volume),
          purpose(purpose)
    {
        // Проверяем объём/фасовку: это обязательная характеристика товара.
        if (volume.empty())
        {
            throw std::invalid_argument("Объём или фасовка не могут быть пустыми.");
        }

        // Проверяем назначение товара.
        if (purpose.empty())
        {
            throw std::invalid_argument("Назначение товара не может быть пустым.");
        }
    }

    const std::string& HealthProduct::getVolume() const noexcept
    {
        return volume;
    }

    const std::string& HealthProduct::getPurpose() const noexcept
    {
        return purpose;
    }

    std::string HealthProduct::getTypeName() const
    {
        // Возвращаем имя типа для полиморфной обработки в коллекции SaleItem.
        return "Оздоровительный товар";
    }

    std::string HealthProduct::getInfo() const
    {
        // Формируем текстовое описание товара для вывода в консоль через Main.
        std::ostringstream out;
        out << "[" << getTypeName() << "]\n";
        out << "ID: " << id << "\n";
        out << "Название: " << name << "\n";
        out << "Цена: " << price << "\n";
        out << "Объём/фасовка: " << volume << "\n";
        out << "Назначение: " << purpose << "\n";
        return out.str();
    }
}
