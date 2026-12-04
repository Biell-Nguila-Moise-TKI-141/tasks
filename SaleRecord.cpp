#include "SaleRecord.h"

#include <sstream>
#include <stdexcept>

namespace miit::pharmacy
{
    SaleRecord::SaleRecord()
        : buyerName(""), dayNumber(0), quantity(0)
    {
        // Конструктор по умолчанию инициализирует поля безопасными значениями.
    }

    SaleRecord::SaleRecord(const std::string& buyerName, const int dayNumber, const int quantity)
        : buyerName(buyerName), dayNumber(dayNumber), quantity(quantity)
    {
        // Проверяем имя покупателя: пустое значение не позволяет идентифицировать покупателя.
        if (buyerName.empty())
        {
            throw std::invalid_argument("Имя покупателя не может быть пустым.");
        }

        // Номер дня не может быть отрицательным, так как отсчёт ведётся от нуля.
        if (dayNumber < 0)
        {
            throw std::invalid_argument("Номер дня продажи не может быть отрицательным.");
        }

        // Количество проданных единиц должно быть положительным.
        if (quantity <= 0)
        {
            throw std::invalid_argument("Количество проданных единиц должно быть положительным.");
        }
    }

    const std::string& SaleRecord::getBuyerName() const noexcept
    {
        return buyerName;
    }

    int SaleRecord::getDayNumber() const noexcept
    {
        return dayNumber;
    }

    int SaleRecord::getQuantity() const noexcept
    {
        return quantity;
    }

    bool SaleRecord::isInPeriod(const int currentDay, const int periodDays) const
    {
        // Проверяем корректность текущего дня учёта.
        if (currentDay < 0)
        {
            throw std::invalid_argument("Текущий день не может быть отрицательным.");
        }

        // Проверяем корректность длины периода.
        if (periodDays <= 0)
        {
            throw std::invalid_argument("Длина периода должна быть положительной.");
        }

        // Вычисляем, сколько дней прошло между текущим днём и днём продажи.
        const int daysPassed = currentDay - dayNumber;

        // Продажа входит в период, если она не из будущего и не старше длины периода.
        return daysPassed >= 0 && daysPassed < periodDays;
    }

    std::string SaleRecord::toString() const
    {
        // Используем stringstream для удобного формирования текстового представления.
        std::ostringstream out;
        out << "Покупатель: " << buyerName
            << ", день: " << dayNumber
            << ", количество: " << quantity;
        return out.str();
    }
}
