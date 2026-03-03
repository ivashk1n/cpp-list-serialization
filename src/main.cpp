#include "serializer.h"
#include "../tests/test_serialization.cpp"
#include <iostream>
#include <filesystem>


int main() {

    try {

        std::cout << "=== Запуск теста ===\n";
        RunSerializationTest(); // выполняем тест

        const std::string filename = "outlet.out";

        std::cout << "\n=== Проверяем создание файла " << filename << " для его заполнения ===\n";
        // Создаём демонстрационный файл, если его нет
        CreateDemoFileIfNotExists(filename);

        std::cout << "\n=== Демонстрация работы с " << filename << " ===\n";

        // Считываем и сразу перезаписываем данные в тот же файл 
        ListNode* head = ListSerializer::Deserialize(filename);
        ListSerializer::Serialize(head, filename);  // теперь только outlet.out

        std::cout << "Готово. Файл " << filename << " лежит в папке проекта\n";

        // -------------------------------
        // Строим список из текстового файла inlet.in
        std::cout << "\n=== Считываем список из текстового файла inlet.in ===\n";
		ListNode* headFromText = ListSerializer::BuildListFromTextFile("../../inlet.in");
        
        std::cout << "Список успешно создан из inlet.in.\n";

        // Сохраняем список в бинарный файл outlet.out
        ListSerializer::Serialize(headFromText, "outlet.out");
        std::cout << "Список успешно сериализован в outlet.out\n";

        // -------------------------------
        // Освобождаем память через отдельную функцию
        FreeList(head);
        FreeList(headFromText);
        std::cout << "Память списков очищена.\n";

	
    	std::cout << "Нажмите Enter для выхода..." << std::endl;
    	std::cin.get(); // ждём нажатия Enter

    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
