
#pragma once
#include <string>

// Узел двусвязного списка с произвольной ссылкой.
// По условию задачи структура не должна модифицироваться.
struct ListNode {
    ListNode* prev = nullptr;   // Указатель на предыдущий элемент
    ListNode* next = nullptr;   // Указатель на следующий элемент
    ListNode* rand = nullptr;   // Произвольная ссылка на элемент списка
    std::string data;           // Пользовательские данные
};
