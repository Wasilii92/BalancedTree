#include <SFML/Graphics.hpp> // Подключаем библиотеку SFML для работы с графикой
#include "Node.h" // Подключаем заголовочный файл, содержащий определение класса Node

// Конструктор класса Node
Node::Node() {
    // Устанавливаем цвет заливки круга, представляющего узел
    circle.setFillColor(sf::Color::Green);
    // Устанавливаем радиус круга
    circle.setRadius(32.0f);
    // Устанавливаем начальную позицию круга на экране
    circle.setPosition(sf::Vector2f(200.0f, 200.0f));

    // Загружаем шрифт из указанного файла
    font.loadFromFile("C:/Users/Пользователь/source/repos/Project12/x64/Debug/Arial.ttf");

    // Устанавливаем загруженный шрифт для текста узла
    text.setFont(font);
    // Устанавливаем цвет текста
    text.setFillColor(sf::Color::Blue);
    // Устанавливаем размер шрифта для текста
    text.setCharacterSize(18);

    // Устанавливаем тип примитивов для массива вершин (линии)
    linestrip.setPrimitiveType(sf::Lines); // Используем Lines вместо LinesStrip
    // Увеличиваем размер массива вершин для хранения двух точек (начало и конец линии)
    linestrip.resize(3); // Две точки для линии (начало и конец)
    // Устанавливаем цвет для каждой точки линии
    for (int i = 0; i < 2; i++) {
        linestrip[i].color = sf::Color::Black; // Устанавливаем цвет линий
    }
}