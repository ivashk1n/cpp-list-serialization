#pragma once
#include "../src/serializer.h"
#include <iostream>
#include <cassert>
#include <filesystem>

// Создаём демонстрационный файл.
inline void CreateDemoFileIfNotExists(const std::string& filename) {

    if (std::filesystem::exists(filename)) {
        std::cout << "Файл уже существует.\n";
        return;
    }

    std::cout << "Создаём демонстрационный файл...\n";

    // Создаём простой список
    ListNode* a = new ListNode();
    ListNode* b = new ListNode();
    ListNode* c = new ListNode();

    a->data = "first";
    b->data = "second";
    c->data = "third";

    a->next = b;
    b->prev = a;
    b->next = c;
    c->prev = b;

    a->rand = c;
    b->rand = a;
    c->rand = nullptr;

    ListSerializer::Serialize(a, filename);

    std::cout << "Файл успешно создан.\n";
}

/*
    Функция тестирования сериализации/десериализации.

    Возвращает true при успешном прохождении теста.
    В случае ошибки выбрасывает исключение или падает на assert.
*/
inline bool RunSerializationTest() {

    std::cout << "[TEST] Начало теста сериализации..." << std::endl;

    // Создаём тестовый список
    ListNode* a = new ListNode();
    ListNode* b = new ListNode();
    ListNode* c = new ListNode();

    a->data = "apple";
    b->data = "banana";
    c->data = "carrot";

    a->next = b;
    b->prev = a;
    b->next = c;
    c->prev = b;

    a->rand = c;
    b->rand = nullptr;
    c->rand = b;

    // Сериализация
    ListSerializer::Serialize(a, "test.bin");

    // Десериализация
    ListNode* head = ListSerializer::Deserialize("test.bin");

    // Проверки
    assert(head->data == "apple");
    assert(head->next->data == "banana");
    assert(head->next->next->data == "carrot");

    assert(head->rand->data == "carrot");
    assert(head->next->rand == nullptr);
    assert(head->next->next->rand->data == "banana");

    std::cout << "[TEST] Тест успешно пройден!" << std::endl;

    return true;
}