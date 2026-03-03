
#pragma once
#include "list_node.h"
#include <string>
#include <cstdint>


// Класс для сериализации и десериализации списка
class ListSerializer {
public:
    static constexpr uint32_t MAX_NODES = 1'000'000;     // Максимальное число узлов
    static constexpr uint32_t MAX_DATA_SIZE = 1000;      // Максимальная длина строки

    // Сериализация (сохранение данных) списка в бинарный файл
    static void Serialize(ListNode* head, const std::string& filename);

    // Десериализация (создаёт копию исходного списка в памяти, но уже с новыми указателями) списка из бинарного файла
    static ListNode* Deserialize(const std::string& filename);

    // Создание списка из текстового файла формата inlet.in
    static ListNode* BuildListFromTextFile(const std::string& filename);
};


/*
    Функция для корректного освобождения памяти двусвязного списка
*/
inline void FreeList(ListNode* head) {
    ListNode* cur = head;
    while (cur) {
        ListNode* next = cur->next;
        delete cur;
        cur = next;
    }
}
