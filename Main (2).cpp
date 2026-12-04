#include <iostream>
#include <memory>
#include <vector>

#include "SaleItem.h"
#include "Drug.h"
#include "HealthProduct.h"
#include "SaleRecord.h"
#include "Pharmacy.h"

/**
 * @brief Точка входа в демонстрационную программу.
 *
 * @details Программа создаёт объекты товаров аптеки, демонстрирует
 * полиморфную работу через коллекцию базового класса SaleItem, а затем
 * выполняет три задания варианта:
 * 1) выводит данные о лекарствах;
 * 2) выводит информацию о продажах выбранного лекарства за неделю, месяц и год;
 * 3) выводит список лекарств, применяемых для выбранного недуга.
 *
 * @return Код завершения программы: 0 при успешном выполнении.
 */
int main()
{
    // Создаём объекты лекарств как объекты производного класса Drug.
    std::shared_ptr<miit::pharmacy::Drug> paracetamol =
        std::make_shared<miit::pharmacy::Drug>(
            "Парацетамол",
            120.50,
            "Таблетки",
            "12.2027",
            "Жаропонижающее и обезболивающее средство.",
            "ФармСтандарт");

    // Добавляем показания (болезни/недуги), для которых применяется лекарство.
    paracetamol->addDisease("Головная боль");
    paracetamol->addDisease("Жар");
    paracetamol->addDisease("Простуда");

    // Добавляем записи о продажах. Номер дня используется для фильтрации по периоду.
    paracetamol->addSale(miit::pharmacy::SaleRecord("Иванов И.И.", 29, 2));   // Попадает в неделю, месяц и год.
    paracetamol->addSale(miit::pharmacy::SaleRecord("Петрова А.С.", 24, 1));  // Попадает в неделю, месяц и год.
    paracetamol->addSale(miit::pharmacy::SaleRecord("Сидоров К.В.", 10, 3));  // Попадает в месяц и год.
    paracetamol->addSale(miit::pharmacy::SaleRecord("Орлова М.П.", 200, 1));  // Не попадает ни в один из периодов при currentDay=30.

    std::shared_ptr<miit::pharmacy::Drug> ambroxol =
        std::make_shared<miit::pharmacy::Drug>(
            "Амброксол",
            245.00,
            "Сироп",
            "06.2028",
            "Муколитическое средство, облегчает отхождение мокроты.",
            "Берлин-Хеми");

    // Добавляем показания для второго лекарства.
    ambroxol->addDisease("Кашель");
    ambroxol->addDisease("Бронхит");

    // Добавляем продажи для второго лекарства.
    ambroxol->addSale(miit::pharmacy::SaleRecord("Кузнецов Д.А.", 28, 1));
    ambroxol->addSale(miit::pharmacy::SaleRecord("Смирнова Е.В.", 5, 2));

    std::shared_ptr<miit::pharmacy::Drug> ibuprofen =
        std::make_shared<miit::pharmacy::Drug>(
            "Ибупрофен",
            180.00,
            "Капсулы",
            "03.2027",
            "Противовоспалительное и обезболивающее средство.",
            "Озон Фарм");

    // Добавляем показания для третьего лекарства.
    ibuprofen->addDisease("Головная боль");
    ibuprofen->addDisease("Зубная боль");

    // Создаём объект второго типа-наследника для демонстрации полиморфизма.
    std::shared_ptr<miit::pharmacy::HealthProduct> vitaminC =
        std::make_shared<miit::pharmacy::HealthProduct>(
            "Витамин C",
            350.00,
            "60 капсул",
            "Поддержка иммунитета в период простуд");

    // Задание из методички: создаём коллекцию объектов базового типа.
    std::vector<std::shared_ptr<miit::pharmacy::SaleItem>> baseCollection;
    baseCollection.push_back(paracetamol);
    baseCollection.push_back(ambroxol);
    baseCollection.push_back(ibuprofen);
    baseCollection.push_back(vitaminC);

    // Заполняем аптеку товарами из базовой коллекции.
    miit::pharmacy::Pharmacy pharmacy;
    for (const std::shared_ptr<miit::pharmacy::SaleItem>& item : baseCollection)
    {
        pharmacy.addItem(item);
    }

    // Демонстрация полиморфизма: обходим коллекцию базового типа и вызываем виртуальные методы.
    std::cout << "=== Полиморфная коллекция товаров аптеки ===\n";
    for (const std::shared_ptr<miit::pharmacy::SaleItem>& item : baseCollection)
    {
        // Вызов getInfo() разрешается во время выполнения в зависимости от реального типа объекта.
        std::cout << "\n" << item->getInfo();
    }

    // Текущий день учёта используется для расчёта периодов продаж.
    const int currentDay = 30;

    // Задание 1: выдача данных о лекарствах.
    std::cout << "\n=== Задание 1: Данные о лекарствах ===\n";
    std::cout << pharmacy.getAllDrugsInfo();

    // Задание 2: информация о продажах покупателям за неделю, месяц и год.
    std::cout << "\n=== Задание 2: Продажи лекарства за неделю, месяц и год ===\n";
    std::cout << "\n--- Неделя (7 дней) ---\n";
    std::cout << pharmacy.getSalesReport("Парацетамол", currentDay, 7);
    std::cout << "\n--- Месяц (30 дней) ---\n";
    std::cout << pharmacy.getSalesReport("Парацетамол", currentDay, 30);
    std::cout << "\n--- Год (365 дней) ---\n";
    std::cout << pharmacy.getSalesReport("Парацетамол", currentDay, 365);

    // Задание 3: список лекарств, применяемых для выбранной болезни (лёгкого недуга).
    std::cout << "\n=== Задание 3: Лекарства для выбранного недуга ===\n";
    std::cout << pharmacy.getDrugsByDiseaseInfo("Кашель");
    std::cout << "\n";
    std::cout << pharmacy.getDrugsByDiseaseInfo("Головная боль");

    return 0;
}
