#pragma once

#include <string>

#include "SaleItem.h"

namespace miit::pharmacy
{
    /**
     * @brief Класс, описывающий оздоровительный товар аптеки.
     *
     * @details Наследуется от SaleItem и представляет товары, не являющиеся
     * лекарствами, например биологически активные добавки или витамины.
     * Класс введён для демонстрации полиморфизма: объекты этого класса
     * могут храниться в коллекции базового типа SaleItem вместе с объектами
     * Drug и обрабатываться через общий интерфейс.
     */
    class HealthProduct : public SaleItem
    {
    private:
        /**
         * @brief Объём или фасовка товара.
         *
         * @details Например: "60 капсул", "250 мл".
         */
        std::string volume;

        /**
         * @brief Назначение или область применения товара.
         *
         * @details Например: "Поддержка иммунитета".
         */
        std::string purpose;

    public:
        /**
         * @brief Конструктор по умолчанию.
         *
         * @details Создаёт оздоровительный товар с пустыми полями,
         * нулевой ценой и автоматически сгенерированным идентификатором.
         */
        HealthProduct();

        /**
         * @brief Конструктор с параметрами.
         *
         * @param name Название товара.
         * @param price Цена товара.
         * @param volume Объём или фасовка товара.
         * @param purpose Назначение товара.
         * @param id Идентификатор товара; если передан 0, идентификатор
         * генерируется автоматически.
         * @throw std::invalid_argument Если название, объём или назначение
         * пусты, цена отрицательная или идентификатор отрицательный.
         */
        HealthProduct(const std::string& name,
                      const double price,
                      const std::string& volume,
                      const std::string& purpose,
                      const int id = 0);

        /**
         * @brief Получить объём или фасовку товара.
         *
         * @return Константная ссылка на строку с объёмом/фасовкой.
         */
        const std::string& getVolume() const noexcept;

        /**
         * @brief Получить назначение товара.
         *
         * @return Константная ссылка на строку с назначением.
         */
        const std::string& getPurpose() const noexcept;

        /**
         * @brief Получить тип товара.
         *
         * @return Строка "Оздоровительный товар".
         */
        std::string getTypeName() const override;

        /**
         * @brief Получить подробную информацию об оздоровительном товаре.
         *
         * @return Строка с подробной информацией о товаре.
         */
        std::string getInfo() const override;
    };
}
