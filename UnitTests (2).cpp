#include "CppUnitTest.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "SaleRecord.h"
#include "SaleItem.h"
#include "Drug.h"
#include "HealthProduct.h"
#include "Pharmacy.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace miit::pharmacy;

namespace PharmacyTests
{
    /**
     * @brief Тесты для класса SaleRecord.
     */
    TEST_CLASS(SaleRecordTests)
    {
    public:
        /**
         * @brief Проверяет создание записи о продаже и работу геттеров.
         */
        TEST_METHOD(ConstructorAndGettersTest)
        {
            // Создаём корректную запись о продаже.
            SaleRecord record("Иванов И.И.", 10, 3);

            // Проверяем, что все поля были сохранены корректно.
            Assert::AreEqual(std::string("Иванов И.И."), record.getBuyerName());
            Assert::AreEqual(10, record.getDayNumber());
            Assert::AreEqual(3, record.getQuantity());
        }

        /**
         * @brief Проверяет валидацию некорректных параметров конструктора.
         */
        TEST_METHOD(ValidationTest)
        {
            // Пустое имя покупателя должно приводить к исключению.
            Assert::ExpectException<std::invalid_argument>([]()
            {
                SaleRecord invalid("", 1, 1);
            });

            // Отрицательный номер дня недопустим.
            Assert::ExpectException<std::invalid_argument>([]()
            {
                SaleRecord invalid("Покупатель", -1, 1);
            });

            // Нулевое или отрицательное количество недопустимо.
            Assert::ExpectException<std::invalid_argument>([]()
            {
                SaleRecord invalid("Покупатель", 1, 0);
            });
        }

        /**
         * @brief Проверяет определение попадания продажи в период.
         */
        TEST_METHOD(IsInPeriodTest)
        {
            // Продажа совершена в день 25, текущий день — 30.
            SaleRecord record("Покупатель", 25, 1);

            // Разница 5 дней, поэтому продажа попадает в неделю (7 дней).
            Assert::IsTrue(record.isInPeriod(30, 7));

            // Продажа также попадает в месяц (30 дней).
            Assert::IsTrue(record.isInPeriod(30, 30));

            // Продажа не попадает в период 5 дней, так как граница периода строгая.
            Assert::IsFalse(record.isInPeriod(30, 5));
        }
    };

    /**
     * @brief Тесты для класса Drug.
     */
    TEST_CLASS(DrugTests)
    {
    public:
        /**
         * @brief Проверяет конструктор, геттеры и строковое представление лекарства.
         */
        TEST_METHOD(ConstructorAndInfoTest)
        {
            // Создаём лекарство с валидными параметрами.
            Drug drug("Парацетамол", 100.0, "Таблетки", "12.2027", "Жаропонижающее", "ФармСтандарт", 1);

            // Проверяем основные поля.
            Assert::AreEqual(1, drug.getId());
            Assert::AreEqual(std::string("Парацетамол"), drug.getName());
            Assert::AreEqual(100.0, drug.getPrice());
            Assert::AreEqual(std::string("Таблетки"), drug.getDosageForm());
            Assert::AreEqual(std::string("12.2027"), drug.getExpirationDate());
            Assert::AreEqual(std::string("Жаропонижающее"), drug.getAnnotation());
            Assert::AreEqual(std::string("ФармСтандарт"), drug.getManufacturer());
            Assert::AreEqual(std::string("Лекарство"), drug.getTypeName());

            // Проверяем, что подробная информация содержит ключевые поля.
            const std::string info = drug.getInfo();
            Assert::IsTrue(info.find("Парацетамол") != std::string::npos);
            Assert::IsTrue(info.find("Таблетки") != std::string::npos);
            Assert::IsTrue(info.find("ФармСтандарт") != std::string::npos);
        }

        /**
         * @brief Проверяет добавление показаний и поиск по болезни.
         */
        TEST_METHOD(DiseaseTest)
        {
            Drug drug("Амброксол", 200.0, "Сироп", "01.2028", "От кашля", "Производитель", 2);

            // Добавляем показания.
            drug.addDisease("Кашель");
            drug.addDisease("Бронхит");

            // Проверяем, что лекарство находится по указанной болезни.
            Assert::IsTrue(drug.treatsDisease("Кашель"));
            Assert::IsTrue(drug.treatsDisease("Бронхит"));

            // Проверяем, что неподходящая болезнь не находится.
            Assert::IsFalse(drug.treatsDisease("Головная боль"));

            // Пустое название болезни должно вызывать исключение.
            Assert::ExpectException<std::invalid_argument>([&drug]()
            {
                drug.addDisease("");
            });
        }

        /**
         * @brief Проверяет формирование отчёта о продажах за период.
         */
        TEST_METHOD(SalesReportTest)
        {
            Drug drug("Ибупрофен", 150.0, "Капсулы", "05.2027", "Обезболивающее", "Производитель", 3);

            // Добавляем продажи в разные дни.
            drug.addSale(SaleRecord("Покупатель 1", 29, 1)); // Входит в неделю при currentDay=30.
            drug.addSale(SaleRecord("Покупатель 2", 15, 2)); // Входит в месяц, но не в неделю.
            drug.addSale(SaleRecord("Покупатель 3", 1, 1));  // Входит в год, но не в месяц.

            // Формируем отчёт за неделю.
            const std::string weekReport = drug.getSalesReport(30, 7);
            Assert::IsTrue(weekReport.find("Покупатель 1") != std::string::npos);
            Assert::IsFalse(weekReport.find("Покупатель 2") != std::string::npos == false ? false : true);

            // Более прямые проверки: покупатель 2 не должен попасть в недельный отчёт.
            Assert::IsTrue(weekReport.find("Покупатель 2") == std::string::npos);

            // Формируем отчёт за месяц.
            const std::string monthReport = drug.getSalesReport(30, 30);
            Assert::IsTrue(monthReport.find("Покупатель 1") != std::string::npos);
            Assert::IsTrue(monthReport.find("Покупатель 2") != std::string::npos);
            Assert::IsTrue(monthReport.find("Покупатель 3") == std::string::npos);

            // Формируем отчёт за год.
            const std::string yearReport = drug.getSalesReport(30, 365);
            Assert::IsTrue(yearReport.find("Покупатель 3") != std::string::npos);
        }
    };

    /**
     * @brief Тесты для класса HealthProduct.
     */
    TEST_CLASS(HealthProductTests)
    {
    public:
        /**
         * @brief Проверяет создание оздоровительного товара и его информацию.
         */
        TEST_METHOD(ConstructorAndInfoTest)
        {
            // Создаём оздоровительный товар.
            HealthProduct product("Витамин C", 350.0, "60 капсул", "Поддержка иммунитета", 10);

            // Проверяем поля объекта.
            Assert::AreEqual(std::string("Витамин C"), product.getName());
            Assert::AreEqual(350.0, product.getPrice());
            Assert::AreEqual(std::string("60 капсул"), product.getVolume());
            Assert::AreEqual(std::string("Поддержка иммунитета"), product.getPurpose());
            Assert::AreEqual(std::string("Оздоровительный товар"), product.getTypeName());

            // Проверяем текстовое представление.
            const std::string info = product.getInfo();
            Assert::IsTrue(info.find("Витамин C") != std::string::npos);
            Assert::IsTrue(info.find("60 капсул") != std::string::npos);
        }
    };

    /**
     * @brief Тесты для класса Pharmacy и полиморфной коллекции.
     */
    TEST_CLASS(PharmacyTestsClass)
    {
    public:
        /**
         * @brief Проверяет полиморфную коллекцию базового типа.
         */
        TEST_METHOD(PolymorphicCollectionTest)
        {
            // Создаём коллекцию базового типа с объектами разных наследников.
            std::vector<std::shared_ptr<SaleItem>> items;
            items.push_back(std::make_shared<Drug>("Лекарство", 100.0, "Таблетки", "01.2027", "Аннотация", "Производитель"));
            items.push_back(std::make_shared<HealthProduct>("БАД", 200.0, "30 капсул", "Иммунитет"));

            // Убеждаемся, что в коллекции два объекта.
            Assert::AreEqual(static_cast<size_t>(2), items.size());

            // Проверяем, что виртуальный метод возвращает разные типы.
            Assert::AreEqual(std::string("Лекарство"), items[0]->getTypeName());
            Assert::AreEqual(std::string("Оздоровительный товар"), items[1]->getTypeName());

            // Проверяем, что виртуальный getInfo() содержит названия конкретных объектов.
            Assert::IsTrue(items[0]->getInfo().find("Лекарство") != std::string::npos);
            Assert::IsTrue(items[1]->getInfo().find("БАД") != std::string::npos);
        }

        /**
         * @brief Проверяет задание 1: выдачу данных о лекарствах.
         */
        TEST_METHOD(GetAllDrugsInfoTest)
        {
            Pharmacy pharmacy;

            // Добавляем лекарство и оздоровительный товар.
            auto drug = std::make_shared<Drug>("Парацетамол", 100.0, "Таблетки", "12.2027", "Аннотация", "Производитель");
            drug->addDisease("Жар");
            pharmacy.addItem(drug);
            pharmacy.addItem(std::make_shared<HealthProduct>("Витамин C", 300.0, "60 капсул", "Иммунитет"));

            // В отчёте о лекарствах должно быть лекарство, но не БАД.
            const std::string report = pharmacy.getAllDrugsInfo();
            Assert::IsTrue(report.find("Парацетамол") != std::string::npos);
            Assert::IsTrue(report.find("Витамин C") == std::string::npos);
        }

        /**
         * @brief Проверяет задание 2: отчёт о продажах за период.
         */
        TEST_METHOD(GetSalesReportTest)
        {
            Pharmacy pharmacy;

            // Создаём лекарство и добавляем продажи.
            auto drug = std::make_shared<Drug>("Парацетамол", 100.0, "Таблетки", "12.2027", "Аннотация", "Производитель");
            drug->addSale(SaleRecord("Покупатель 1", 29, 1));
            drug->addSale(SaleRecord("Покупатель 2", 10, 2));
            pharmacy.addItem(drug);

            // Недельный отчёт должен содержать только свежую продажу.
            const std::string weekReport = pharmacy.getSalesReport("Парацетамол", 30, 7);
            Assert::IsTrue(weekReport.find("Покупатель 1") != std::string::npos);
            Assert::IsTrue(weekReport.find("Покупатель 2") == std::string::npos);

            // Месячный отчёт должен содержать обе продажи.
            const std::string monthReport = pharmacy.getSalesReport("Парацетамол", 30, 30);
            Assert::IsTrue(monthReport.find("Покупатель 2") != std::string::npos);

            // Поиск несуществующего лекарства должен возвращать сообщение, а не исключение.
            const std::string missing = pharmacy.getSalesReport("Несуществующее", 30, 7);
            Assert::IsTrue(missing.find("не найдено") != std::string::npos);
        }

        /**
         * @brief Проверяет задание 3: поиск лекарств по болезни.
         */
        TEST_METHOD(GetDrugsByDiseaseInfoTest)
        {
            Pharmacy pharmacy;

            // Создаём лекарства с разными показаниями.
            auto drug1 = std::make_shared<Drug>("Парацетамол", 100.0, "Таблетки", "12.2027", "Аннотация", "Производитель");
            drug1->addDisease("Головная боль");
            drug1->addDisease("Жар");

            auto drug2 = std::make_shared<Drug>("Амброксол", 200.0, "Сироп", "06.2028", "Аннотация", "Производитель");
            drug2->addDisease("Кашель");

            pharmacy.addItem(drug1);
            pharmacy.addItem(drug2);

            // Поиск по головной боли должен найти только Парацетамол.
            const std::string headacheReport = pharmacy.getDrugsByDiseaseInfo("Головная боль");
            Assert::IsTrue(headacheReport.find("Парацетамол") != std::string::npos);
            Assert::IsTrue(headacheReport.find("Амброксол") == std::string::npos);

            // Поиск по неизвестной болезни должен вернуть сообщение об отсутствии.
            const std::string emptyReport = pharmacy.getDrugsByDiseaseInfo("Аллергия");
            Assert::IsTrue(emptyReport.find("не найдены") != std::string::npos);
        }

        /**
         * @brief Проверяет валидацию входных данных в Pharmacy.
         */
        TEST_METHOD(ValidationTest)
        {
            Pharmacy pharmacy;

            // Нельзя добавить пустой указатель.
            Assert::ExpectException<std::invalid_argument>([&pharmacy]()
            {
                pharmacy.addItem(nullptr);
            });

            // Пустое название лекарства в отчёте продаж недопустимо.
            Assert::ExpectException<std::invalid_argument>([&pharmacy]()
            {
                pharmacy.getSalesReport("", 30, 7);
            });

            // Пустое название болезни в поиске недопустимо.
            Assert::ExpectException<std::invalid_argument>([&pharmacy]()
            {
                pharmacy.getDrugsByDiseaseInfo("");
            });
        }
    };
}
