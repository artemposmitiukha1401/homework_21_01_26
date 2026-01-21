#include <fstream>
#include <iostream>
#include <thread>

std::mutex m;

const std::vector<std::string> text = {
    "Stars", "shine", "silently", "across", "the", "night", "sky,",
    "carrying", "stories", "older", "than", "time.",

    "Each", "light", "is", "a", "memory", "from", "the", "past,",
    "traveling", "millions", "of", "years", "to", "reach", "us.",

    "They", "remind", "us", "that", "even", "in", "darkness,",
    "there", "is", "order,", "beauty,", "and", "direction."
};


void WriteFile() {
    m.lock();
    std::ofstream sample_text("sample_text.txt", std::ios::trunc);
    if (sample_text.is_open()) {
        for (int word = 0; word < text.size(); ++word)
            sample_text << text[word] << " ";
    }
    else {
        std::cerr << "Unable to open file.\n";
        return;
    }
    m.unlock();
    sample_text.close();
    std::cout << "Write completed!\n";
}
void ReadFile() {
    m.lock();
    std::ifstream sample_text("sample_text.txt");
    if (sample_text.is_open()) {
        std::string word;
        while (sample_text >> word) std::cout << word << " ";
    }
    else {
        std::cerr << "Unable to open file.\n";
        return;
    }
    std::cout << std::endl;
    m.unlock();
    std::cout << "Read completed!\n";
}

int main() {


    // В основном потоке создать файл
    // Создать потоковые функции:
    // * запись информации в файл
    // * Чтение информации из файла
    // Реализовать атомарный доступ к разделяемому ресурсу(файл), пр помощи мьютекса.
    // Показать результат работы
    std::thread t_1(&WriteFile);
    std::thread t_2(&ReadFile);

    t_1.join();
    t_2.join();

    return 0;
}