#include <iostream>
#include <SFML/Graphics.hpp>
#include "Tree.h"
#include "UI.h"
#include "Node.h"
using namespace std;

int main()
{
    // Создание окна размером 1500x900 с заголовком "Balanced Tree"
    sf::RenderWindow window(sf::VideoMode(1500, 900), "Balanced Tree");

    // Настройка камеры (вида) для отображения содержимого
    sf::View view(sf::FloatRect(0, 0, window.getSize().x, window.getSize().y));
    view.setCenter(sf::Vector2f(window.getSize().x / 2, window.getSize().y / 2)); // Центрирование камеры

    sf::Clock clock;         // Таймер для анимаций
    bool search1 = false;    // Флаг состояния поиска

    Tree tree;                // Экземпляр дерева
    UI ui;                   // Экземпляр пользовательского интерфейса
    ui.settitle(window);     // Инициализация заголовка окна
    Node* t = NULL;          // Временный указатель для найденного узла
    string str1 = "";        // Строка для ввода данных

    // Главный цикл приложения
    while (window.isOpen()) {
        sf::Event event;

        // Обработка событий
        while (window.pollEvent(event)) {
            switch (event.type) {
            case sf::Event::Closed: // Закрытие окна
                window.close();
                break;

            case sf::Event::KeyPressed: // Обработка нажатия клавиш
                // Ввод цифр 0-9 (коды клавиш SFML 26-35)
                if (event.text.unicode >= 26 && event.text.unicode <= 35) {
                    // Конвертация в символ ASCII ('0'-'9')
                    char temp = event.text.unicode + 22;
                    str1 += temp;
                    (ui.text).setString(str1); // Обновление текстового поля
                }
                else if (event.key.code == sf::Keyboard::Escape) { // Закрытие по ESC
                    window.close();
                }
                else if (event.text.unicode == 59) { // Обработка Backspace
                    str1.pop_back();
                    ui.text.setString(str1);
                }

                // Управление камерой
                switch (event.key.code) {
                case sf::Keyboard::Right: // Пан вправо
                    view.move(sf::Vector2f(-4.f, 0));
                    break;
                case sf::Keyboard::Left:  // Пан влево
                    view.move(sf::Vector2f(4.f, 0.f));
                    break;
                case sf::Keyboard::Down:  // Пан вниз
                    view.move(sf::Vector2f(0, -4.f));
                    break;
                case sf::Keyboard::Up:    // Пан вверх
                    view.move(sf::Vector2f(0.f, 4.f));
                    break;
                case sf::Keyboard::I:     // Приближение (Zoom In)
                    view.zoom(0.99f);
                    break;
                case sf::Keyboard::O:     // Отдаление (Zoom Out)
                    view.zoom(1.01f);
                    break;
                default:
                    break;

                    // Обработка кликов мыши
                case sf::Event::MouseButtonPressed:
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        // Кнопки обходов дерева
                        if (ui.button[0].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                            tree.PreorderTraversal(); // Прямой обход
                            tree.HighlightTraversal(tree.getroot(), window, clock);
                        }
                        if (ui.button[1].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                            tree.InorderTraversal(); // Симметричный обход
                            tree.HighlightTraversal(tree.getroot(), window, clock);
                        }
                        if (ui.button[2].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                            tree.PostorderTraversal(); // Обратный обход
                            tree.HighlightTraversal(tree.getroot(), window, clock);
                        }
                    }
                    break;
                }
                break;

            default:
                break;
            }

            // Обработка кликов по кнопкам (ввод, удаление, поиск)
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                // Кнопка вставки
                if (ui.button[0].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y) && !str1.empty()) {
                    if (tree.getroot() == NULL) {
                        tree.setroot(tree.Insert(tree.getroot(), atoi(str1.c_str()))); // Инициализация корня
                    }
                    else {
                        tree.Insert(tree.getroot(), atoi(str1.c_str())); // Вставка узла
                    }
                    str1.clear();
                    ui.text.setString(str1);
                }

                // Кнопка удаления
                if (ui.button[1].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y) && !str1.empty()) {
                    tree.Delete(atoi(str1.c_str()), tree.getroot()); // Удаление узла
                    str1.clear();
                    ui.text.setString(str1);
                }

                // Кнопка поиска
                if (ui.button[2].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y) && !str1.empty()) {
                    if (!search1) {
                        t = tree.Search(atoi(str1.c_str()), tree.getroot()); // Поиск узла
                        tree.setspcolor(t, search1, clock); // Подсветка узла
                    }
                    str1.clear();
                    ui.text.setString(str1);
                }

                // Кнопки расчета среднего значения
                if (ui.button[3].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                    std::vector<int> values;
                    tree.PreorderTraversal(tree.getroot(), values); // Прямой обход
                    float average = tree.CalculateAverage(values); // Расчет среднего
                    ui.setResultText(std::to_string(average));
                    tree.HighlightTraversal(tree.getroot(), window, clock);
                }
                if (ui.button[4].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                    std::vector<int> values;
                    tree.InorderTraversal(tree.getroot(), values); // Симметричный обход
                    float average = tree.CalculateAverage(values);
                    ui.setResultText(std::to_string(average));
                    tree.HighlightTraversal(tree.getroot(), window, clock);
                }
                if (ui.button[5].getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                    std::vector<int> values;
                    tree.PostorderTraversal(tree.getroot(), values); // Обратный обход
                    float average = tree.CalculateAverage(values);
                    ui.setResultText(std::to_string(average));
                    tree.HighlightTraversal(tree.getroot(), window, clock);
                }

                // Кнопка смены ориентации дерева
                if (ui.orientationButton.getGlobalBounds().contains(sf::Mouse::getPosition(window).x, sf::Mouse::getPosition(window).y)) {
                    tree.toggleOrientation(); // Горизонтальная/вертикальная ориентация
                }
            }
        }

        // Сброс подсветки через 1 секунду
        if (search1 == true) {
            if (clock.getElapsedTime().asMilliseconds() > 1000) {
                tree.setbackcolor(t, search1); // Возврат стандартного цвета
            }
        }

        // Отрисовка кадра
        window.clear(sf::Color(87, 80, 80)); // Очистка экрана
        window.setView(view); // Установка камеры
        tree.setCordinate(tree.getroot(), 250); // Расчет координат узлов
        tree.draw(tree.getroot(), window); // Отрисовка дерева
        window.setView(window.getDefaultView()); // Сброс камеры
        ui.UIdraw(window); // Отрисовка интерфейса
        window.display(); // Обновление экрана
    }
    return 0;
}