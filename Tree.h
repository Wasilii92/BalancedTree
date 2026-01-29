#pragma once // Защита от повторного включения заголовка
#include <iostream> // Подключение библиотеки для ввода/вывода
#include <SFML/Graphics.hpp> // Подключение библиотеки SFML для работы с графикой
#include "Node.h" // Подключение заголовка для определения структуры узла дерева
using namespace std; // Использование стандартного пространства имен

class Tree // Объявление класса для AVL-дерева
{
private:
    Node* root; // Указатель на корень дерева

    // Прототипы методов для выполнения вращений
    Node* LLRotation(Node*); // Левое-левое вращение
    Node* LRRotation(Node*); // Левое-правое вращение
    Node* RLRotation(Node*); // Правое-левое вращение
    Node* RRRotation(Node*); // Правое-правое вращение
    int NodeHeight(Node*); // Метод для вычисления высоты узла
    int BalanceFactor(Node*); // Метод для вычисления балансового фактора узла
    Node* pre(Node*); // Метод для нахождения предшественника узла
    Node* succ(Node*); // Метод для нахождения последователя узла

public:
    Tree(); // Конструктор класса
    ~Tree(); // Деструктор класса
    Node* Insert(Node*, int); // Метод для вставки узла с заданным значением
    Node* Delete(int key, Node*); // Метод для удаления узла с заданным ключом
    Node* getroot(); // Метод для получения корня дерева
    void setroot(Node*); // Метод для установки корня дерева
    bool isHorizontal; // Флаг для определения ориентации (горизонтальное/вертикальное положение)

    // Метод для отрисовки дерева
    void draw(Node*, sf::RenderWindow&);

    // Метод для установки координат узла
    void setCordinate(Node* q, int dist);

    // Методы для вызова обходов дерева
    void PreorderTraversal(); // Метод для обхода в предварительном порядке
    void InorderTraversal(); // Метод для обхода в симметричном порядке
    void PostorderTraversal(); // Метод для обхода в постфиксном порядке

    // Методы для обходов и вычисления среднего
    void PreorderTraversal(Node* q, vector<int>& values); // Обход в предварительном порядке с сохранением значений
    void InorderTraversal(Node* q, vector<int>& values); // Обход в симметричном порядке с сохранением значений
    void PostorderTraversal(Node* q, vector<int>& values); // Обход в постфиксном порядке с сохранением значений
    float CalculateAverage(const vector<int>& values); // Метод для вычисления среднего значения из вектора

    // Метод для выделения узлов во время обхода
    void HighlightTraversal(Node*, sf::RenderWindow&, sf::Clock&);

    // Метод для переключения ориентации дерева
    void toggleOrientation();

    // Методы для установки координат узлов в зависимости от ориентации
    void setHorizontalCordinate(Node* q, int x, int y, int dist); // Установка координат для горизонтального положения
    void setVerticalCordinate(Node* q, int x, int y, int dist); // Установка координат для вертикального положения

    // Метод для изменения цвета фона узла
    void setbackcolor(Node*, bool&);

    Node* Search(int, Node*); // Метод для поиска узла с заданным значением
    void setspcolor(Node*, bool&, sf::Clock&); // Метод для установки цвета узла с учетом времени
};