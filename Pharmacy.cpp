#include "Pharmacy.h"

#include <sstream>
#include <stdexcept>

#include "StringUtils.h"

namespace miit::pharmacy
{
    std::shared_ptr<Drug> Pharmacy::findDrugByName(const std::string& drugName) const
    {
        // Перебираем все товары в коллекции базового типа.
        for (const std::shared_ptr<SaleItem>& item : items)
        {
            // Пытаемся привести базовый указатель к Drug.
            // Если приведение успешно, текущий товар является лекарством.
            std::shared_ptr<Drug> drug = std::dynamic_pointer_cast<Drug>(item);
            if (drug != nullptr && detail::equalsIgnoreCase(drug->getName(), drugName))
            {
                return drug;
            }
        }

        // Если лекарство с заданным названием не найдено, возвращаем пустой указатель.
        return nullptr;
    }

    void Pharmacy::addItem(const std::shared_ptr<SaleItem>& item)
    {
        // Нельзя добавить пустой указатель: это привело бы к ошибкам при обходе коллекции.
        if (item == nullptr)
        {
            throw std::invalid_argument("Нельзя добавить пустой товар в аптеку.");
        }

        // Сохраняем товар в полиморфной коллекции.
        items.push_back(item);
    }

    const std::vector<std::shared_ptr<SaleItem>>& Pharmacy::getItems() const noexcept
    {
        return items;
    }

    std::string Pharmacy::getAllDrugsInfo() const
    {
        std::ostringstream out;
        out << "=== Данные о лекарствах в аптеке ===\n";

        int drugCount = 0;

        // Обходим коллекцию товаров и выбираем только объекты типа Drug.
        for (const std::shared_ptr<SaleItem>& item : items)
        {
            std::shared_ptr<Drug> drug = std::dynamic_pointer_cast<Drug>(item);
            if (drug != nullptr)
            {
                ++drugCount;
                out << "\nЛекарство №" << drugCount << "\n";
                // Используем виртуальный метод getInfo(), реализованный в Drug.
                out << drug->getInfo();
            }
        }

        // Если лекарств не оказалось, возвращаем понятное сообщение.
        if (drugCount == 0)
        {
            out << "Лекарства отсутствуют.\n";
        }

        return out.str();
    }

    std::string Pharmacy::getSalesReport(const std::string& drugName,
                                         const int currentDay,
                                         const int periodDays) const
    {
        // Проверяем входные параметры до поиска лекарства.
        if (drugName.empty())
        {
            throw std::invalid_argument("Название лекарства не может быть пустым.");
        }

        if (currentDay < 0)
        {
            throw std::invalid_argument("Текущий день не может быть отрицательным.");
        }

        if (periodDays <= 0)
        {
            throw std::invalid_argument("Длина периода должна быть положительной.");
        }

        // Ищем лекарство по названию в коллекции аптеки.
        const std::shared_ptr<Drug> drug = findDrugByName(drugName);
        if (drug == nullptr)
        {
            return "Лекарство \"" + drugName + "\" не найдено в аптеке.\n";
        }

        // Делегируем формирование отчёта самому объекту Drug.
        return drug->getSalesReport(currentDay, periodDays);
    }

    std::string Pharmacy::getDrugsByDiseaseInfo(const std::string& disease) const
    {
        // Пустой запрос болезни не позволяет выполнить поиск.
        if (disease.empty())
        {
            throw std::invalid_argument("Название болезни не может быть пустым.");
        }

        std::ostringstream out;
        out << "=== Лекарства для недуга: \"" << disease << "\" ===\n";

        int foundCount = 0;

        // Перебираем товары и проверяем только лекарства.
        for (const std::shared_ptr<SaleItem>& item : items)
        {
            std::shared_ptr<Drug> drug = std::dynamic_pointer_cast<Drug>(item);
            if (drug != nullptr && drug->treatsDisease(disease))
            {
                ++foundCount;
                out << foundCount << ". " << drug->getName()
                    << " (форма выпуска: " << drug->getDosageForm()
                    << ", цена: " << drug->getPrice()
                    << ", изготовитель: " << drug->getManufacturer() << ")\n";
            }
        }

        // Если подходящих лекарств нет, сообщаем об этом явно.
        if (foundCount == 0)
        {
            out << "Подходящие лекарства не найдены.\n";
        }

        return out.str();
    }
}
