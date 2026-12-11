#include "Drug.h"

#include <sstream>
#include <stdexcept>

#include "StringUtils.h"

namespace miit::pharmacy
{
    Drug::Drug()
        : SaleItem("Без названия", 0.0),
          dosageForm(""),
          expirationDate(""),
          annotation(""),
          manufacturer(""),
          diseases(),
          sales()
    {
        // Конструктор по умолчанию создаёт пустой объект лекарства.
        // Базовый класс SaleItem инициализируется безопасными значениями.
    }

    Drug::Drug(const std::string& name,
               const double price,
               const std::string& dosageForm,
               const std::string& expirationDate,
               const std::string& annotation,
               const std::string& manufacturer,
               const int id)
        : SaleItem(name, price, id),
          dosageForm(dosageForm),
          expirationDate(expirationDate),
          annotation(annotation),
          manufacturer(manufacturer),
          diseases(),
          sales()
    {
        // Проверяем обязательные строковые поля, специфичные для лекарства.
        if (dosageForm.empty())
        {
            throw std::invalid_argument("Форма выпуска не может быть пустой.");
        }

        if (expirationDate.empty())
        {
            throw std::invalid_argument("Срок годности не может быть пустым.");
        }

        if (annotation.empty())
        {
            throw std::invalid_argument("Аннотация не может быть пустой.");
        }

        if (manufacturer.empty())
        {
            throw std::invalid_argument("Изготовитель не может быть пустым.");
        }
    }

    const std::string& Drug::getDosageForm() const noexcept
    {
        return dosageForm;
    }

    const std::string& Drug::getExpirationDate() const noexcept
    {
        return expirationDate;
    }

    const std::string& Drug::getAnnotation() const noexcept
    {
        return annotation;
    }

    const std::string& Drug::getManufacturer() const noexcept
    {
        return manufacturer;
    }

    const std::vector<std::string>& Drug::getDiseases() const noexcept
    {
        return diseases;
    }

    const std::vector<SaleRecord>& Drug::getSales() const noexcept
    {
        return sales;
    }

    void Drug::addDisease(const std::string& disease)
    {
        // Пустое название болезни не несёт полезной информации.
        if (disease.empty())
        {
            throw std::invalid_argument("Название болезни не может быть пустым.");
        }

        // Добавляем болезнь в список показаний.
        diseases.push_back(disease);
    }

    void Drug::addSale(const SaleRecord& sale)
    {
        // Добавляем запись о продаже в историю продаж лекарства.
        sales.push_back(sale);
    }

    bool Drug::treatsDisease(const std::string& disease) const
    {
        // Просматриваем все показания и ищем совпадение без учёта регистра.
        for (const std::string& currentDisease : diseases)
        {
            if (detail::equalsIgnoreCase(currentDisease, disease))
            {
                return true;
            }
        }

        // Если ни одно показание не совпало, лекарство не подходит для этой болезни.
        return false;
    }

    std::string Drug::getSalesReport(const int currentDay, const int periodDays) const
    {
        // Проверка параметров периода выполняется также в SaleRecord::isInPeriod,
        // но здесь она даёт более понятное сообщение в контексте отчёта.
        if (currentDay < 0)
        {
            throw std::invalid_argument("Текущий день не может быть отрицательным.");
        }

        if (periodDays <= 0)
        {
            throw std::invalid_argument("Длина периода должна быть положительной.");
        }

        std::ostringstream out;
        out << "Отчёт о продажах лекарства \"" << name << "\""
            << " за период " << periodDays << " дн."
            << " (текущий день: " << currentDay << "):\n";

        int salesCount = 0;
        int totalQuantity = 0;

        // Перебираем все продажи и включаем в отчёт только попавшие в период.
        for (const SaleRecord& sale : sales)
        {
            if (sale.isInPeriod(currentDay, periodDays))
            {
                out << "  - " << sale.toString() << "\n";
                ++salesCount;
                totalQuantity += sale.getQuantity();
            }
        }

        // Если продаж за период не было, добавляем информативное сообщение.
        if (salesCount == 0)
        {
            out << "  Продаж за выбранный период не найдено.\n";
        }
        else
        {
            // Итоговая строка помогает быстро оценить объём продаж за период.
            out << "Итого: продаж = " << salesCount
                << ", продано единиц = " << totalQuantity << "\n";
        }

        return out.str();
    }

    std::string Drug::getTypeName() const
    {
        // Возвращаем человекочитаемое имя типа для полиморфного вывода.
        return "Лекарство";
    }

    std::string Drug::getInfo() const
    {
        // Формируем подробное многострочное описание лекарства.
        std::ostringstream out;
        out << "[" << getTypeName() << "]\n";
        out << "ID: " << id << "\n";
        out << "Название: " << name << "\n";
        out << "Цена: " << price << "\n";
        out << "Форма выпуска: " << dosageForm << "\n";
        out << "Срок годности: " << expirationDate << "\n";
        out << "Изготовитель: " << manufacturer << "\n";
        out << "Аннотация: " << annotation << "\n";
        out << "Показания: ";

        // Если список показаний пуст, выводим явное сообщение.
        if (diseases.empty())
        {
            out << "нет данных";
        }
        else
        {
            // Перечисляем все болезни через запятую.
            for (size_t i = 0; i < diseases.size(); ++i)
            {
                out << diseases[i];
                if (i + 1 < diseases.size())
                {
                    out << ", ";
                }
            }
        }

        out << "\n";
        out << "Количество записей о продажах: " << sales.size() << "\n";
        return out.str();
    }
}
