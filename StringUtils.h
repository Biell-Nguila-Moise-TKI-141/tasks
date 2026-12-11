#pragma once

#include <cctype>
#include <cstddef>
#include <string>

namespace miit::pharmacy::detail
{
    /**
     * @brief Сравнить две строки без учёта регистра латинских букв
     * @param left Первая строка
     * @param right Вторая строка
     * @return true, если строки совпадают с точностью до регистра
     * @details Раньше эта функция дублировалась в Drug.cpp и Pharmacy.cpp.
     * Теперь она лежит в одном месте, и оба файла используют общую версию.
     * Символы сначала приводятся к unsigned char, чтобы std::tolower корректно
     * работал и с байтами старше 127.
     */
    inline bool equalsIgnoreCase(const std::string& left, const std::string& right)
    {
        if (left.size() != right.size())
        {
            return false;
        }

        for (std::size_t i = 0; i < left.size(); ++i)
        {
            const unsigned char leftChar = static_cast<unsigned char>(left[i]);
            const unsigned char rightChar = static_cast<unsigned char>(right[i]);
            if (std::tolower(leftChar) != std::tolower(rightChar))
            {
                return false;
            }
        }

        return true;
    }
}
