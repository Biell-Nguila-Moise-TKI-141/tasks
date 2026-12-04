#pragma once

#include <string>
#include <vector>

#include "SaleItem.h"
#include "SaleRecord.h"

namespace miit::pharmacy
{
    /**
     * @brief Класс, описывающий лекарственный препарат.
     *
     * @details Наследуется от абстрактного базового класса SaleItem и
     * расширяет его данными, специфичными для лекарства: форма выпуска,
     * срок годности, аннотация, изготовитель, список показаний (болезней)
     * и история продаж. Класс используется для выполнения заданий по
     * выдаче информации о лекарствах, отчётов о продажах и поиска
     * лекарств по болезни.
     */
    class Drug : public SaleItem
    {
    private:
        /**
         * @brief Форма выпуска лекарства.
         *
         * @details Например: таблетки, сироп, капсулы, мазь.
         */
        std::string dosageForm;

        /**
         * @brief Срок годности лекарства.
         *
         * @details Хранится в текстовом виде, например "12.2027".
         */
        std::string expirationDate;

        /**
         * @brief Аннотация или краткое описание лекарства.
         */
        std::string annotation;

        /**
         * @brief Название изготовителя лекарства.
         */
        std::string manufacturer;

        /**
         * @brief Список болезней или недугов, для которых применяется лекарство.
         */
        std::vector<std::string> diseases;

        /**
         * @brief История продаж данного лекарства.
         */
        std::vector<SaleRecord> sales;

    public:
        /**
         * @brief Конструктор по умолчанию.
         *
         * @details Создаёт объект лекарства с пустыми строковыми полями,
         * нулевой ценой и автоматически сгенерированным идентификатором.
         */
        Drug();

        /**
         * @brief Конструктор с параметрами.
         *
         * @param name Название лекарства.
         * @param price Цена лекарства.
         * @param dosageForm Форма выпуска лекарства.
         * @param expirationDate Срок годности лекарства.
         * @param annotation Аннотация к лекарству.
         * @param manufacturer Изготовитель лекарства.
         * @param id Идентификатор лекарства; если передан 0, идентификатор
         * генерируется автоматически.
         * @throw std::invalid_argument Если название пустое, цена отрицательная,
         * идентификатор отрицательный, форма выпуска, срок годности,
         * аннотация или изготовитель пусты.
         */
        Drug(const std::string& name,
             const double price,
             const std::string& dosageForm,
             const std::string& expirationDate,
             const std::string& annotation,
             const std::string& manufacturer,
             const int id = 0);

        /**
         * @brief Получить форму выпуска лекарства.
         *
         * @return Константная ссылка на строку с формой выпуска.
         */
        const std::string& getDosageForm() const noexcept;

        /**
         * @brief Получить срок годности лекарства.
         *
         * @return Константная ссылка на строку со сроком годности.
         */
        const std::string& getExpirationDate() const noexcept;

        /**
         * @brief Получить аннотацию к лекарству.
         *
         * @return Константная ссылка на строку с аннотацией.
         */
        const std::string& getAnnotation() const noexcept;

        /**
         * @brief Получить название изготовителя.
         *
         * @return Константная ссылка на строку с названием изготовителя.
         */
        const std::string& getManufacturer() const noexcept;

        /**
         * @brief Получить список болезней, для которых применяется лекарство.
         *
         * @return Константная ссылка на вектор строк с названиями болезней.
         */
        const std::vector<std::string>& getDiseases() const noexcept;

        /**
         * @brief Получить историю продаж лекарства.
         *
         * @return Константная ссылка на вектор записей о продажах.
         */
        const std::vector<SaleRecord>& getSales() const noexcept;

        /**
         * @brief Добавить болезнь в список показаний лекарства.
         *
         * @param disease Название болезни или недуга.
         * @throw std::invalid_argument Если название болезни пустое.
         */
        void addDisease(const std::string& disease);

        /**
         * @brief Добавить запись о продаже лекарства.
         *
         * @param sale Запись о продаже.
         */
        void addSale(const SaleRecord& sale);

        /**
         * @brief Проверить, применяется ли лекарство для указанной болезни.
         *
         * @details Сравнение выполняется без учёта регистра символов,
         * чтобы поиск был устойчив к различиям в написании.
         *
         * @param disease Название болезни для проверки.
         * @return true, если лекарство применяется при указанной болезни;
         * иначе false.
         */
        bool treatsDisease(const std::string& disease) const;

        /**
         * @brief Сформировать отчёт о продажах лекарства за период.
         *
         * @details В отчёт включаются только те продажи, которые попадают
         * в заданный период относительно текущего дня. Период задаётся
         * в днях: 7 — неделя, 30 — месяц, 365 — год.
         *
         * @param currentDay Текущий номер дня учёта.
         * @param periodDays Длина периода в днях.
         * @return Строка с отчётом о продажах за период. Если продаж
         * за период нет, возвращается строка с соответствующим сообщением.
         * @throw std::invalid_argument Если текущий день отрицательный
         * или длина периода не положительная.
         */
        std::string getSalesReport(const int currentDay, const int periodDays) const;

        /**
         * @brief Получить тип товара.
         *
         * @return Строка "Лекарство".
         */
        std::string getTypeName() const override;

        /**
         * @brief Получить подробную информацию о лекарстве.
         *
         * @details Формирует многострочное текстовое описание лекарства,
         * включающее идентификатор, название, цену, форму выпуска,
         * срок годности, изготовителя, аннотацию и список показаний.
         *
         * @return Строка с подробной информацией о лекарстве.
         */
        std::string getInfo() const override;
    };
}
