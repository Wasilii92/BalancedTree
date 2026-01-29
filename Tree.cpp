#include <iostream> // Подключение библиотеки для ввода/вывода
#include "Tree.h" // Подключение заголовка класса AVL-дерева
using namespace std; // Использование стандартного пространства имен

// Конструктор класса Avl
Tree::Tree()
{
    root = NULL; // Инициализация корня дерева как NULL (пустое дерево)
    isHorizontal = false; // По умолчанию дерево вертикальное
}

// Деструктор класса Avl
Tree::~Tree()
{
    
}

// Метод для вычисления высоты узла
int Tree::NodeHeight(Node* q)
{
    if (q == NULL) // Если узел пустой, высота равна 0
        return 0;

    // Получение высоты левого и правого дочерних узлов
    int Hlchild = q && q->lchild ? q->lchild->height : 0; // Высота левого дочернего узла
    int Hrchild = q && q->rchild ? q->rchild->height : 0; // Высота правого дочернего узла

    // Возвращаем высоту узла, добавляя 1 к высоте большего дочернего узла
    return (Hrchild > Hlchild ? Hrchild + 1 : Hlchild + 1);
}

// Метод для вычисления балансового фактора узла
int Tree::BalanceFactor(Node* q)
{
    if (q == NULL) // Если узел пустой, балансовый фактор равен 0
        return 0;

    // Получение высоты левого и правого дочерних узлов
    int Hlchild = q && q->lchild ? q->lchild->height : 0; // Высота левого дочернего узла
    int Hrchild = q && q->rchild ? q->rchild->height : 0; // Высота правого дочернего узла

    // Возвращаем разницу высот левого и правого дочерних узлов (балансовый фактор)
    return (Hlchild - Hrchild);
}

// Метод для вставки нового узла с заданным ключом в AVL-дерево
Node* Tree::Insert(Node* q, int key)
{
    Node* t = NULL; // Указатель на новый узел
    if (q == NULL) // Если текущий узел пустой
    {
        t = new Node; // Создаем новый узел
        t->data = key; // Устанавливаем значение ключа
        t->height = 1; // Устанавливаем высоту узла равной 1
        t->lchild = t->rchild = NULL; // Левый и правый дочерние узлы пустые
        return t; // Возвращаем новый узел
    }

    // Если ключ больше, вставляем в правое поддерево
    if (q->data < key)
    {
        q->rchild = Tree::Insert(q->rchild, key);
    }
    // Если ключ меньше, вставляем в левое поддерево
    else if (q->data > key)
    {
        q->lchild = Tree::Insert(q->lchild, key);
    }

    // Обновляем высоту текущего узла
    q->height = Tree::NodeHeight(q);

    // Проверка на балансировку и выполнение необходимых вращений
    if (BalanceFactor(q) == 2 && BalanceFactor(q->lchild) == 1)
        return LLRotation(q); // Левое-левое вращение
    if (BalanceFactor(q) == 2 && BalanceFactor(q->lchild) == -1)
        return LRRotation(q); // Левое-правое вращение
    if (BalanceFactor(q) == -2 && BalanceFactor(q->rchild) == -1)
        return RRRotation(q); // Правое-правое вращение
    if (BalanceFactor(q) == -2 && BalanceFactor(q->rchild) == 1)
        return RLRotation(q); // Правое-левое вращение

    return q; // Возвращаем текущий узел
}

// Метод для удаления узла с заданным ключом из AVL-дерева
Node* Tree::Delete(int key, Node* p)
{
    Node* q; // Указатель на узел, который будет использован при замене
    if (p == NULL) // Если текущий узел пустой
        return NULL; // Возвращаем NULL

    // Если узел - лист и его значение равно ключу
    if (!p->lchild && !p->rchild && p->data == key)
    {
        if (p == root) // Если узел - корень
            root = NULL; // Устанавливаем корень в NULL
        delete p; // Освобождаем память
        return NULL; // Возвращаем NULL
    }

    // Если ключ меньше, продолжаем поиск в левом поддереве
    if (key < p->data)
        p->lchild = Delete(key, p->lchild);
    // Если ключ больше, продолжаем поиск в правом поддереве
    else if (key > p->data)
        p->rchild = Delete(key, p->rchild);
    else // Если ключ найден
    {
        // Если левое поддерево больше по высоте
        if (NodeHeight(p->lchild) > NodeHeight(p->rchild))
        {
            q = pre(p->lchild); // Находим предшественника
            p->data = q->data; // Копируем значение предшественника в текущий узел
            p->lchild = Delete(q->data, p->lchild); // Удаляем предшественника из левого поддерева
        }
        else // Если правое поддерево больше или равно по высоте
        {
            q = succ(p->rchild); // Находим последователя
            p->data = q->data; // Копируем значение последователя в текущий узел
            p->rchild = Delete(q->data, p->rchild); // Удаляем последователя из правого поддерева
        }
    }

    if (!p) // Если текущий узел стал NULL
        return p; // Возвращаем NULL

    // Обновляем высоту текущего узла
    p->height = NodeHeight(p);

    // Проверка на балансировку и выполнение необходимых вращений
    if (BalanceFactor(p) == 2 && BalanceFactor(p->lchild) == 1)
        return LLRotation(p); // Левое-левое вращение
    if (BalanceFactor(p) == 2 && BalanceFactor(p->lchild) == -1)
        return LRRotation(p); // Левое-правое вращение
    if (BalanceFactor(p) == 2 && BalanceFactor(p->lchild) == 0)
        return LLRotation(p); // Левое-левое вращение (если высота левого поддерева равна нулю)
    if (BalanceFactor(p) == -2 && BalanceFactor(p->rchild) == -1)
        return RRRotation(p); // Правое-правое вращение
    if (BalanceFactor(p) == -2 && BalanceFactor(p->rchild) == 1)
        return RLRotation(p); // Правое-левое вращение
    if (BalanceFactor(p) == -2 && BalanceFactor(p->rchild) == 0)
        return RRRotation(p); // Правое-правое вращение (если высота правого поддерева равна нулю)
    return p; // Возвращаем текущий узел после удаления
}

// Левое-левое вращение для балансировки дерева
Node* Tree::LLRotation(Node* q)
{
    Node* ql = q->lchild; // Левый дочерний узел текущего узла
    Node* qlr = ql->rchild; // Правый дочерний узел левого узла

    // Выполняем вращение
    q->lchild = qlr; // Левое поддерево текущего узла теперь указывает на правый дочерний узел левого узла
    ql->rchild = q; // Левый узел становится новым корнем поддерева

    // Обновляем высоты узлов
    q->height = NodeHeight(q); // Высота текущего узла
    ql->height = NodeHeight(ql); // Высота нового корня (левого узла)

    // Если текущий узел был корнем дерева, обновляем корень
    if (q == root)
        root = ql;

    return ql; // Возвращаем новый корень поддерева
}

// Левое-правое вращение для балансировки дерева
Node* Tree::LRRotation(Node* q)
{
    Node* ql = q->lchild; // Левый дочерний узел текущего узла
    Node* qlr = ql->rchild; // Правый дочерний узел левого узла

    // Выполняем двойное вращение
    ql->rchild = qlr->lchild; // Правый дочерний узел левого узла указывает на левый дочерний узел правого узла
    q->lchild = qlr->rchild; // Текущий узел указывает на правый дочерний узел правого узла
    qlr->lchild = ql; // Новый корень поддерева теперь указывает на левый узел
    qlr->rchild = q; // Новый корень поддерева указывает на текущий узел

    // Обновляем высоты узлов
    q->height = NodeHeight(q); // Высота текущего узла
    ql->height = NodeHeight(ql); // Высота левого узла
    qlr->height = NodeHeight(qlr); // Высота нового корня (правого узла)

    // Если текущий узел был корнем дерева, обновляем корень
    if (q == root)
        root = qlr;

    return qlr; // Возвращаем новый корень поддерева
}

// Правое-левое вращение для балансировки дерева
Node* Tree::RLRotation(Node* q)
{
    Node* qr = q->rchild; // Правый дочерний узел текущего узла
    Node* qrl = qr->lchild; // Левый дочерний узел правого узла

    // Выполняем двойное вращение
    qr->lchild = qrl->rchild; // Правый дочерний узел правого узла указывает на правый дочерний узел левого узла
    q->rchild = qrl->lchild; // Текущий узел указывает на левый дочерний узел левого узла
    qrl->rchild = qr; // Новый корень поддерева теперь указывает на правый узел
    qrl->lchild = q; // Новый корень поддерева указывает на текущий узел

    // Обновляем высоты узлов
    q->height = NodeHeight(q); // Высота текущего узла
    qr->height = NodeHeight(qr); // Высота правого узла
    qrl->height = NodeHeight(qrl); // Высота нового корня (левого узла)

    // Если текущий узел был корнем дерева, обновляем корень
    if (q == root)
        root = qrl;

    return qrl; // Возвращаем новый корень поддерева
}

// Правое-правое вращение для балансировки дерева
Node* Tree::RRRotation(Node* q)
{
    Node* qr = q->rchild; // Правый дочерний узел текущего узла
    Node* qrl = qr->lchild; // Левый дочерний узел правого узла

    // Выполняем вращение
    q->rchild = qrl; // Текущий узел указывает на левый дочерний узел правого узла
    qr->lchild = q; // Правый узел становится новым корнем поддерева, указывая на текущий узел

    // Обновляем высоты узлов
    q->height = NodeHeight(q); // Высота текущего узла
    qr->height = NodeHeight(qr); // Высота нового корня (правого узла)

    // Если текущий узел был корнем дерева, обновляем корень
    if (q == root)
        root = qr;

    return qr; // Возвращаем новый корень поддерева
}

// Метод для получения корня AVL-дерева
Node* Tree::getroot()
{
    return root; // Возвращаем указатель на корень дерева
}

// Метод для установки корня AVL-дерева
void Tree::setroot(Node* q)
{
    root = q; // Устанавливаем указатель на новый корень дерева
}

// Метод для нахождения предшественника в порядке обхода (inorder predecessor)
Node* Tree::pre(Node* p)
{
    // Ищем правую ветвь самого правого узла в левом поддереве
    while (p && p->rchild)
        p = p->rchild; // Перемещаемся вправо до тех пор, пока есть правые дочерние узлы
    return p; // Возвращаем найденный узел, который является предшественником
}

// Метод для нахождения преемника в порядке обхода (inorder successor)
Node* Tree::succ(Node* p)
{
    // Ищем левую ветвь самого левого узла в правом поддереве
    while (p && p->lchild)
        p = p->lchild; // Перемещаемся влево до тех пор, пока есть левые дочерние узлы
    return p; // Возвращаем найденный узел, который является преемником
}

// Метод для отрисовки узлов AVL-дерева
void Tree::draw(Node* q, sf::RenderWindow& window) {
    // Проверяем, существует ли узел
    if (q) {
        // Отрисовываем круг, представляющий узел
        window.draw(q->circle);
        // Отрисовываем текст, связанный с узлом
        window.draw(q->text);

        // Отрисовываем линии, если у узла есть хотя бы две вершины для линии
        if (q->linestrip.getVertexCount() >= 2) {
            window.draw(q->linestrip); // Рисуем линию, соединяющую узел с его родителем
        }

        // Рекурсивно отрисовываем левое поддерево
        draw(q->lchild, window);
        // Рекурсивно отрисовываем правое поддерево
        draw(q->rchild, window);
    }
}

// Метод для установки вертикальных координат узлов AVL-дерева
void Tree::setVerticalCordinate(Node* q, int x, int y, int dist) {
    // Проверяем, существует ли узел
    if (q) {
        // Устанавливаем позицию круга узла
        q->circle.setPosition(x, y);
        // Устанавливаем позицию текста узла, немного смещая его от центра круга
        q->text.setPosition(x + 18, y + 20);
        // Устанавливаем текст узла, отображая его значение
        q->text.setString(to_string(q->data));

        // Очищаем линии, чтобы подготовить их к новой отрисовке
        q->linestrip.clear();
        q->linestrip.setPrimitiveType(sf::Lines); // Устанавливаем тип примитива как линии

        // Если у узла есть левый ребенок
        if (q->lchild) {
            int childX = x - dist; // Смещаем координату X влево для левого ребенка
            int childY = y + 100;  // Смещаем координату Y вниз для левого ребенка
            // Устанавливаем позицию круга левого ребенка
            q->lchild->circle.setPosition(childX / 2, childY / 2);
            // Устанавливаем позицию текста левого ребенка
            q->lchild->text.setPosition(childX + 18, childY + 20);

            // Добавляем линию от родителя к левому ребенку
            q->linestrip.append(sf::Vertex(sf::Vector2f(x, y + q->circle.getRadius()), sf::Color::Black)); // Начало линии от нижнего края родителя
            q->linestrip.append(sf::Vertex(sf::Vector2f(childX, childY + q->lchild->circle.getRadius()), sf::Color::Black)); // Конец линии у верхнего края левого ребенка

            // Рекурсивно устанавливаем координаты для левого ребенка
            setVerticalCordinate(q->lchild, childX, childY, dist / 2);
        }

        // Если у узла есть правый ребенок
        if (q->rchild) {
            int childX = x + dist; // Смещаем координату X вправо для правого ребенка
            int childY = y + 100;  // Смещаем координату Y вниз для правого ребенка
            // Устанавливаем позицию круга правого ребенка
            q->rchild->circle.setPosition(childX, childY);
            // Устанавливаем позицию текста правого ребенка
            q->rchild->text.setPosition(childX + 18, childY + 20);

            // Добавляем линию от родителя к правому ребенку
            q->linestrip.append(sf::Vertex(sf::Vector2f(x + q->circle.getRadius() * 2, y + q->circle.getRadius()), sf::Color::Black)); // Начало линии от нижнего края родителя
            q->linestrip.append(sf::Vertex(sf::Vector2f(childX + q->rchild->circle.getRadius() * 2, childY + q->rchild->circle.getRadius()), sf::Color::Black)); // Конец линии у верхнего края правого ребенка

            // Рекурсивно устанавливаем координаты для правого ребенка
            setVerticalCordinate(q->rchild, childX, childY, dist / 2);
        }
    }
}

// Метод для установки координат узлов AVL-дерева
void Tree::setCordinate(Node* q, int dist) {
    // Проверяем, существует ли узел
    if (q) {
        // В зависимости от значения isHorizontal, вызываем соответствующий метод для установки координат
        if (isHorizontal) {
            setHorizontalCordinate(q, 140, 300, dist); // Горизонтальное расположение
        }
        else {
            setVerticalCordinate(q, 600, 140, dist);   // Вертикальное расположение
        }
    }
}

// Метод для установки горизонтальных координат узлов AVL-дерева
void Tree::setHorizontalCordinate(Node* q, int x, int y, int dist) {
    // Проверяем, существует ли узел
    if (q) {
        // Устанавливаем позицию круга узла
        q->circle.setPosition(x, y);
        // Устанавливаем позицию текста узла, немного смещая его от центра круга
        q->text.setPosition(x + 18, y + 20);
        // Устанавливаем текст узла, отображая его значение
        q->text.setString(to_string(q->data));

        // Очищаем линии, чтобы подготовить их к новой отрисовке
        q->linestrip.clear();
        q->linestrip.setPrimitiveType(sf::Lines); // Устанавливаем тип примитива как линии

        // Если у узла есть левый ребенок
        if (q->lchild) {
            int childX = x + dist * 0.8; // Смещаем координату X вправо для левого ребенка
            int childY = y - dist / 2;    // Смещаем координату Y вверх для левого ребенка
            // Устанавливаем позицию круга левого ребенка
            q->lchild->circle.setPosition(childX, childY);
            // Устанавливаем позицию текста левого ребенка
            q->lchild->text.setPosition(childX + 18, childY + 20);

            // Добавляем линию от родителя к левому ребенку
            q->linestrip.append(sf::Vertex(sf::Vector2f(x + q->circle.getRadius() * 2, y + q->circle.getRadius()), sf::Color::Black)); // Начало линии от правого края родителя
            q->linestrip.append(sf::Vertex(sf::Vector2f(childX - q->lchild->circle.getRadius() / 10, childY + q->lchild->circle.getRadius()), sf::Color::Black)); // Конец линии у левого края левого ребенка

            // Рекурсивно устанавливаем координаты для левого ребенка
            setHorizontalCordinate(q->lchild, childX, childY, dist / 2);
        }

        // Если у узла есть правый ребенок
        if (q->rchild) {
            int childX = x + dist * 0.8; // Смещаем координату X вправо для правого ребенка
            int childY = y + dist / 2;    // Смещаем координату Y вниз для правого ребенка
            // Устанавливаем позицию круга правого ребенка
            q->rchild->circle.setPosition(childX, childY);
            // Устанавливаем позицию текста правого ребенка
            q->rchild->text.setPosition(childX + 18, childY + 20);

            // Добавляем линию от родителя к правому ребенку
            q->linestrip.append(sf::Vertex(sf::Vector2f(x + q->circle.getRadius() * 2, y + q->circle.getRadius()), sf::Color::Black)); // Начало линии от правого края родителя
            q->linestrip.append(sf::Vertex(sf::Vector2f(childX - q->rchild->circle.getRadius() / 10, childY + q->rchild->circle.getRadius()), sf::Color::Black)); // Конец линии у левого края правого ребенка

            // Рекурсивно устанавливаем координаты для правого ребенка
            setHorizontalCordinate(q->rchild, childX, childY, dist / 2);
        }
    }
}

// Метод для поиска узла с заданным ключом в AVL-дереве
Node* Tree::Search(int key, Node* q) {
    // Если узел пуст, возвращаем nullptr
    if (q == NULL)
        return q;
    // Если данные узла совпадают с ключом, возвращаем указатель на узел
    else if (q->data == key)
        return q;
    // Если ключ меньше данных узла, продолжаем поиск в левом поддереве
    else if (key < q->data)
        return Search(key, q->lchild);
    // Если ключ больше данных узла, продолжаем поиск в правом поддереве
    else if (key > q->data)
        return Search(key, q->rchild);
    // Если ключ не найден, возвращаем nullptr
    return NULL;
}

// Метод для установки цвета узла на желтый и запуска таймера
void Tree::setspcolor(Node* t, bool& value, sf::Clock& clock) {
    // Проверяем, существует ли узел и не установлен ли цвет еще
    if (t && value == false) {
        // Устанавливаем цвет круга узла на желтый
        t->circle.setFillColor(sf::Color::Yellow);
        value = true; // Устанавливаем флаг, что цвет уже изменен
        clock.restart(); // Перезапускаем таймер
    }
}

// Метод для возврата цвета узла к зеленому
void Tree::setbackcolor(Node* t, bool& value) {
    // Устанавливаем цвет круга узла на зеленый
    t->circle.setFillColor(sf::Color::Green);
    value = false; // Сбрасываем флаг, что цвет изменен
}

// Метод для обхода AVL-дерева в порядке Preorder (предварительный обход)
void Tree::PreorderTraversal(Node* q, std::vector<int>& values) {
    // Если узел не пустой
    if (q) {
        // Добавляем данные узла в вектор значений
        values.push_back(q->data);
        // Рекурсивно обходим левое поддерево
        PreorderTraversal(q->lchild, values);
        // Рекурсивно обходим правое поддерево
        PreorderTraversal(q->rchild, values);
    }
}

// Метод для обхода AVL-дерева в порядке Inorder (симметричный обход)
void Tree::InorderTraversal(Node* q, std::vector<int>& values) {
    // Если узел не пустой
    if (q) {
        // Рекурсивно обходим левое поддерево
        InorderTraversal(q->lchild, values);
        // Добавляем данные узла в вектор значений
        values.push_back(q->data);
        // Рекурсивно обходим правое поддерево
        InorderTraversal(q->rchild, values);
    }
}

// Метод для обхода AVL-дерева в порядке Postorder (последовательный обход)
void Tree::PostorderTraversal(Node* q, std::vector<int>& values) {
    // Проверяем, существует ли узел
    if (q) {
        // Рекурсивно обходим левое поддерево
        PostorderTraversal(q->lchild, values);
        // Рекурсивно обходим правое поддерево
        PostorderTraversal(q->rchild, values);
        // Добавляем данные узла в вектор значений после обхода детей
        values.push_back(q->data);
    }
}

// Метод для вычисления среднего значения элементов в векторе
float Tree::CalculateAverage(const std::vector<int>& values) {
    // Если вектор пуст, возвращаем 0.0
    if (values.empty()) return 0.0f;

    int sum = 0; // Переменная для хранения суммы значений
    // Проходим по всем элементам вектора и суммируем их
    for (int value : values) {
        sum += value;
    }
    // Возвращаем среднее значение, приводя сумму к типу float
    return static_cast<float>(sum) / values.size();
}

// Метод для подсветки узлов во время обхода дерева
void Tree::HighlightTraversal(Node* q, sf::RenderWindow& window, sf::Clock& clock) {
    // Проверяем, существует ли узел
    if (q) {
        q->circle.setFillColor(sf::Color::Red); // Подсвечиваем текущий узел красным цветом
        window.clear(sf::Color(87, 80, 80)); // Очищаем окно с заданным фоном
        draw(root, window); // Отрисовываем дерево
        window.display(); // Обновляем окно
        sf::sleep(sf::milliseconds(500)); // Задержка для визуализации

        // Рекурсивно обходим левое поддерево
        HighlightTraversal(q->lchild, window, clock);
        // Рекурсивно обходим правое поддерево
        HighlightTraversal(q->rchild, window, clock);

        // Возвращаем цвет узла к зеленому
        q->circle.setFillColor(sf::Color::Green);
        window.clear(sf::Color(87, 80, 80)); // Очищаем окно с заданным фоном
        draw(root, window); // Отрисовываем дерево
        window.display(); // Обновляем окно
    }
}
// Метод для выполнения обхода AVL-дерева в порядке Preorder
void Tree::PreorderTraversal() {
    std::vector<int> values; // Вектор для хранения значений узлов
    PreorderTraversal(root, values); // Вызов основного метода обхода
    float average = CalculateAverage(values); // Вычисление среднего значения узлов
    std::cout << "Preorder Traversal: "; // Вывод заголовка
    // Вывод значений узлов в порядке обхода
    for (int value : values) {
        std::cout << value << " ";
    }
    std::cout << "\nAverage: " << average << std::endl; // Вывод среднего значения
}

// Перегруженный метод для выполнения обхода AVL-дерева в порядке Inorder
void Tree::InorderTraversal() {
    std::vector<int> values; // Вектор для хранения значений узлов
    InorderTraversal(root, values); // Вызов основного метода обхода
    float average = CalculateAverage(values); // Вычисление среднего значения узлов
    std::cout << "Inorder Traversal: "; // Вывод заголовка
    // Вывод значений узлов в порядке обхода
    for (int value : values) {
        std::cout << value << " ";
    }
    std::cout << "\nAverage: " << average << std::endl; // Вывод среднего значения
}

// Перегруженный метод для выполнения обхода AVL-дерева в порядке Postorder
void Tree::PostorderTraversal() {
    std::vector<int> values; // Вектор для хранения значений узлов
    PostorderTraversal(root, values); // Вызов основного метода обхода
    float average = CalculateAverage(values); // Вычисление среднего значения узлов
    std::cout << "Postorder Traversal: "; // Вывод заголовка
    // Вывод значений узлов в порядке обхода
    for (int value : values) {
        std::cout << value << " ";
    }
    std::cout << "\nAverage: " << average << std::endl; // Вывод среднего значения
}

// Метод для переключения ориентации дерева (горизонтальная/вертикальная)
void Tree::toggleOrientation() {
    isHorizontal = !isHorizontal; // Переключаем флаг ориентации
    setCordinate(root, 200); // Обновляем координаты узлов при переключении ориентации
}