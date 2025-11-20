#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits> 

const std::string NOTES_FILE = "notes.txt";

std::vector<std::string> loadNotes() {
    std::vector<std::string> notes;
    std::ifstream file(NOTES_FILE);
    std::string line;
    if (file.is_open()) {
        while (std::getline(file, line)) {
            notes.push_back(line);
        }
        file.close();
    }
    else {
        std::cerr << "Не удалось открыть файл " << NOTES_FILE << " для чтения." << std::endl;
    }
    return notes;
}

void saveNotes(const std::vector<std::string>& notes) {
    std::ofstream file(NOTES_FILE);
    if (file.is_open()) {
        for (const auto& note : notes) {
            file << note << std::endl;
        }
        file.close();
    }
    else {
        std::cerr << "Не удалось открыть файл " << NOTES_FILE << " для записи." << std::endl;
    }
}
void displayNotes(const std::vector<std::string>& notes) {
    if (notes.empty()) {
        std::cout << "Нет заметок." << std::endl;
    }
    else {
        for (size_t i = 0; i < notes.size(); ++i) {
            std::cout << i + 1 << ". " << notes[i] << std::endl;
        }
    }
}
void addNote(std::vector<std::string>& notes) {
    std::string note;
    std::cout << "Введите новую заметку: ";
    std::cin.ignore(); 
    std::getline(std::cin, note);
    notes.push_back(note);
    std::cout << "Заметка добавлена." << std::endl;
}
void deleteNote(std::vector<std::string>& notes) {
    if (notes.empty()) {
        std::cout << "Нет заметок для удаления." << std::endl;
        return;
    }

    size_t index;
    std::cout << "Введите номер заметки для удаления: ";
    std::cin >> index;

    if (std::cin.fail()) {
        std::cout << "Некорректный ввод. Введите число." << std::endl;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Очистка потока ввода
        return;
    }

    if (index > 0 && index <= notes.size()) {
        notes.erase(notes.begin() + index - 1);
        std::cout << "Заметка удалена." << std::endl;
    }
    else {
        std::cout << "Некорректный номер заметки." << std::endl;
    }
}
int showMenu() {
    int choice;
    std::cout << "\nМеню:" << std::endl;
    std::cout << "1. Показать заметки" << std::endl;
    std::cout << "2. Добавить заметку" << std::endl;
    std::cout << "3. Удалить заметку" << std::endl;
    std::cout << "4. Выход" << std::endl;
    std::cout << "Выберите действие: ";
    std::cin >> choice;
    return choice;
}

int main() {
    setlocale(LC_ALL, "ru");
    std::vector<std::string> notes = loadNotes();

    int choice;
    do {
        choice = showMenu();

        switch (choice) {
        case 1:
            displayNotes(notes);
            break;
        case 2:
            addNote(notes);
            break;
        case 3:
            deleteNote(notes);
            break;
        case 4:
            std::cout << "Выход из программы." << std::endl;
            break;
        default:
            std::cout << "Некорректный выбор. Попробуйте еще раз." << std::endl;
        }

        saveNotes(notes); 
    } while (choice != 4);

    return 0;
}