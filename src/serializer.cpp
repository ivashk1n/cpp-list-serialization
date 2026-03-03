#include "serializer.h"
#include <fstream>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <sstream>
#include <iostream>

/*
    Сериализация двусвязного списка ListNode в бинарный файл.
    Каждому узлу присваивается индекс, который используется
    для сохранения поля rand.
*/
void ListSerializer::Serialize(ListNode* head, const std::string& filename) {

    // Открываем бинарный файл для записи
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Не удалось открыть файл для записи");

    // Вектор всех узлов списка для присвоения индексов
    std::vector<ListNode*> nodes;

    // Словарь для быстрого поиска индекса по указателю на узел
    std::unordered_map<ListNode*, uint32_t> index_map;

    // Проходим по списку, собираем все узлы
    for (ListNode* cur = head; cur != nullptr; cur = cur->next) {

        // Проверяем ограничение по максимальному числу узлов
        if (nodes.size() >= MAX_NODES) {
            throw std::runtime_error("Превышено максимальное число узлов (10^6)");
        }

        // Сохраняем индекс текущего узла
        index_map[cur] = static_cast<uint32_t>(nodes.size());

        // Добавляем узел в список
        nodes.push_back(cur);
    }

    // Записываем количество узлов в файл
    uint32_t count = static_cast<uint32_t>(nodes.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    // Сохраняем каждый узел по порядку
    for (auto node : nodes) {

        // Длина строки data
        uint32_t size = static_cast<uint32_t>(node->data.size());

        // Проверяем ограничение по длине строки
        if (size > MAX_DATA_SIZE) {
            throw std::runtime_error("Превышена максимальная длина строки (1000 символов)");
        }

        // Сохраняем размер строки
        out.write(reinterpret_cast<const char*>(&size), sizeof(size));

        // Сохраняем сами данные строки
        out.write(node->data.data(), size);

        // Определяем индекс узла, на который указывает rand
        int32_t rand_index = -1; // -1 означает nullptr
        if (node->rand) {
            rand_index = static_cast<int32_t>(index_map[node->rand]);
        }

        // Записываем индекс rand
        out.write(reinterpret_cast<const char*>(&rand_index), sizeof(rand_index));
    }
}

/*
    Десериализация двусвязного списка из бинарного файла.
    Восстанавливает prev, next и rand по индексам.
*/
ListNode* ListSerializer::Deserialize(const std::string& filename) {

    // Открываем файл для чтения
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Не удалось открыть файл для чтения");

    // Считываем количество узлов
    uint32_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));

    // Проверка ограничения на максимальное число узлов
    if (count > MAX_NODES) {
        throw std::runtime_error("Превышено максимальное число узлов (10^6)");
    }

    // Если список пустой
    if (count == 0) return nullptr;

    // Создаём вектор узлов
    std::vector<ListNode*> nodes(count);
    for (uint32_t i = 0; i < count; ++i) {
        nodes[i] = new ListNode(); // создаём новый узел
    }

    // Читаем данные каждого узла
    for (uint32_t i = 0; i < count; ++i) {

        uint32_t size = 0;
        in.read(reinterpret_cast<char*>(&size), sizeof(size));

        // Проверка длины строки
        if (size > MAX_DATA_SIZE) {
            throw std::runtime_error("Превышена максимальная длина строки (1000 символов)");
        }

        // Считываем строку data
        nodes[i]->data.resize(size);
        in.read(&nodes[i]->data[0], size);

        // Считываем индекс rand
        int32_t rand_index = -1;
        in.read(reinterpret_cast<char*>(&rand_index), sizeof(rand_index));

        // Восстанавливаем rand
        if (rand_index >= 0 && rand_index < static_cast<int32_t>(count)) {
            nodes[i]->rand = nodes[rand_index];
        }

        // Восстанавливаем prev/next
        if (i > 0) {
            nodes[i]->prev = nodes[i - 1];
            nodes[i - 1]->next = nodes[i];
        }
    }

    // Возвращаем указатель на голову списка
    return nodes[0];
}

/*
    Построение двусвязного списка из текстового файла формата:
    <data>;<rand_index>
    - data — строка с данными узла
    - rand_index — индекс узла, на который будет указывать rand (или -1 для nullptr)
*/
ListNode* ListSerializer::BuildListFromTextFile(const std::string& filename) {

    // Открываем текстовый файл для чтения
    std::ifstream infile(filename);
    if (!infile)
        throw std::runtime_error("Не удалось открыть файл " + filename);

    // Вектор для хранения указателей на созданные узлы
    std::vector<ListNode*> nodes;
    // Вектор для хранения индексов rand для каждого узла
    std::vector<int> rand_indices;

    std::string line;
    while (std::getline(infile, line)) {
        // Пропускаем пустые строки
        if (line.empty()) continue;

        // Разделяем строку по символу ';'
        std::stringstream ss(line);
        std::string data, rand_str;

        // Получаем данные узла и индекс rand
        if (!std::getline(ss, data, ';') || !std::getline(ss, rand_str)) {
            throw std::runtime_error("Некорректная строка: " + line);
        }

        // Конвертируем индекс rand из строки в int
        int rand_index = std::stoi(rand_str);

        // Создаём новый узел и записываем data
        ListNode* node = new ListNode();
        node->data = data;

        // Сохраняем узел в массив и соответствующий rand индекс
        nodes.push_back(node);
        rand_indices.push_back(rand_index);
    }

    // Связываем prev/next для двусвязного списка
    for (size_t i = 0; i < nodes.size(); ++i) {
        if (i > 0) {
            nodes[i]->prev = nodes[i - 1];   // текущий узел → предыдущий
            nodes[i - 1]->next = nodes[i];   // предыдущий узел → текущий
        }
    }


    // Связываем произвольные указатели rand
    for (size_t i = 0; i < nodes.size(); ++i) {
        int ri = rand_indices[i]; // индекс узла для rand
        if (ri >= 0 && ri < static_cast<int>(nodes.size())) {
            nodes[i]->rand = nodes[ri]; // устанавливаем rand
        }
        // если ri == -1 → rand остаётся nullptr
    }

    // Возвращаем указатель на первый узел списка, либо nullptr если список пуст
    return nodes.empty() ? nullptr : nodes[0];
}
