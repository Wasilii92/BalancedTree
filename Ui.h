#pragma once // Защита от повторного включения файла

#include <SFML/Graphics.hpp> // Подключаем библиотеку SFML для работы с графикой
#include <iostream> // Подключаем библиотеку для ввода-вывода
using namespace std; // Используем пространство имен std для удобства

// Класс, представляющий пользовательский интерфейс (UI)
class UI
{
private:
    sf::RectangleShape rectangle; // Прямоугольник, используемый в интерфейсе
    sf::Text buttontext[7]; // Массив текстов для кнопок
    sf::Text mesg; // Текст сообщения
    sf::Text titleText; // Заголовок интерфейса
    sf::Font font; // Шрифт, используемый в интерфейсе
    sf::Text resultText; // Поле для вывода результата

public:
    UI(); // Конструктор класса UI
    sf::Text text; // Текст, который может быть отображен в интерфейсе
    sf::RectangleShape button[7]; // Массив кнопок
    sf::RectangleShape orientationButton; // Кнопка для переключения ориентации
    sf::Text orientationButtonText; // Текст на кнопке для переключения ориентации

    // Метод для загрузки шрифта
    void fontLoad();
    // Метод для загрузки кнопок
    void buttonLoad();
    // Метод для создания прямоугольников
    void rectmaking();
    // Метод для отрисовки пользовательского интерфейса
    void UIdraw(sf::RenderWindow&);
    // Метод для установки заголовка интерфейса
    void settitle(sf::RenderWindow&);
    // Метод для добавления кнопок для обхода (траверсала)
    void AddTraversalButtons();
    // Метод для установки текста результата
    void setResultText(const std::string& result);
    // Метод для добавления кнопки для переключения ориентации
    void AddOrientationButton();
};