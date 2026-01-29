#include "UI.h"

// Конструктор класса UI
UI::UI()
{
    fontLoad(); // Загружаем шрифт для интерфейса
    rectmaking(); // Создаем прямоугольники для интерфейса
    buttonLoad(); // Загружаем и инициализируем кнопки
    AddTraversalButtons(); // Добавляем кнопки для выполнения обходов
    AddOrientationButton(); // Добавляем кнопку для переключения ориентации

    // Настраиваем текст для отображения результата
    resultText.setFont(font); // Устанавливаем шрифт для текста результата
    resultText.setCharacterSize(19); // Устанавливаем размер шрифта
    resultText.setFillColor(sf::Color::White); // Устанавливаем цвет текста
    resultText.setPosition(sf::Vector2f(1300.f, 700.f)); // Устанавливаем позицию текста ниже кнопок
    resultText.setString("Average: "); // Устанавливаем начальную строку текста результата
}

// Метод для загрузки шрифта
void UI::fontLoad()
{
    // Загружаем шрифт из указанного файла
    if (!font.loadFromFile("C:/Users/Пользователь/source/repos/Project12/x64/Debug/Arial.ttf"))
    {
        cout << "UI font not load"; // Выводим сообщение об ошибке, если шрифт не загружен
    }
}

// Метод для загрузки и инициализации кнопок
void UI::buttonLoad() {
    for (int i = 0; i < 3; i++) { // Инициализируем только первые 3 кнопки
        static float k = 110.f; // Начальная позиция по вертикали для кнопок
        button[i].setFillColor(sf::Color(255, 0, 255, 150)); // Устанавливаем цвет кнопки с прозрачностью
        button[i].setOutlineColor(sf::Color::Black); // Устанавливаем цвет обводки кнопки
        button[i].setOutlineThickness(2); // Устанавливаем толщину обводки кнопки
        button[i].setSize(sf::Vector2f(140.f, 51.f)); // Устанавливаем размер кнопки
        button[i].setPosition(sf::Vector2f(1300.f, k)); // Устанавливаем позицию кнопки
        k += 80.f; // Увеличиваем вертикальную позицию для следующей кнопки

        // Массив строк для текстов кнопок
        string string2[3] = { "Insert", "Delete", "Search" };
        buttontext[i].setCharacterSize(19); // Устанавливаем размер шрифта для текста кнопки
        buttontext[i].setPosition(sf::Vector2f(button[i].getPosition().x + 24, button[i].getPosition().y + 15)); // Устанавливаем позицию текста внутри кнопки
        buttontext[i].setString(string2[i]); // Устанавливаем текст для кнопки
        buttontext[i].setFillColor(sf::Color::Black); // Устанавливаем цвет текста кнопки
        buttontext[i].setFont(font); // Устанавливаем шрифт для текста кнопки
    }
}
// Метод для создания текстового поля (прямоугольника)
void UI::rectmaking()
{
    rectangle.setFillColor(sf::Color::White); // Устанавливаем цвет заливки прямоугольника в белый
    rectangle.setSize(sf::Vector2f(140.f, 40.f)); // Устанавливаем размер прямоугольника
    rectangle.setPosition(sf::Vector2f(1300.00f, 41.f)); // Устанавливаем позицию прямоугольника на экране

    // Настройка текста, который будет отображаться в текстовом поле
    text.setCharacterSize(19); // Устанавливаем размер шрифта для текста
    text.setFont(font); // Устанавливаем шрифт для текста
    text.setFillColor(sf::Color::Red); // Устанавливаем цвет текста в красный
    text.setPosition(sf::Vector2f(rectangle.getPosition().x + 4, rectangle.getPosition().y + 10)); // Устанавливаем позицию текста внутри прямоугольника

    // Настройка сообщения, которое будет отображаться над текстовым полем
    mesg.setCharacterSize(13); // Устанавливаем размер шрифта для сообщения
    mesg.setFont(font); // Устанавливаем шрифт для сообщения
    mesg.setString("Enter Number:"); // Устанавливаем текст сообщения
    mesg.setFillColor(sf::Color(13, 56, 37)); // Устанавливаем цвет сообщения
    mesg.setPosition(sf::Vector2f(rectangle.getPosition().x, rectangle.getPosition().y - 25)); // Устанавливаем позицию сообщения немного выше текстового поля
}

// Метод для установки заголовка интерфейса
void UI::settitle(sf::RenderWindow& window)
{
    titleText.setCharacterSize(40); // Устанавливаем размер шрифта для заголовка
    titleText.setOutlineColor(sf::Color::Black); // Устанавливаем цвет обводки заголовка в черный
    titleText.setOutlineThickness(2); // Устанавливаем толщину обводки заголовка
    titleText.setPosition(sf::Vector2f(window.getSize().x * 3 / 9, window.getSize().y * 1 / 29)); // Устанавливаем позицию заголовка на экране
    titleText.setFont(font); // Устанавливаем шрифт для заголовка
    titleText.setString("BALANCED TREE"); // Устанавливаем текст заголовка
    titleText.setFillColor(sf::Color::Blue); // Устанавливаем цвет заголовка в синий
}

// Метод для отрисовки элементов пользовательского интерфейса на окне
void UI::UIdraw(sf::RenderWindow& window)
{
    // Отрисовываем кнопки и их текст
    for (int i = 0; i < 6; i++)
    {
        window.draw(button[i]); // Отрисовка кнопки
        window.draw(buttontext[i]); // Отрисовка текста на кнопке
    }

    // Отрисовываем остальные элементы интерфейса
    window.draw(mesg); // Отрисовка сообщения
    window.draw(rectangle); // Отрисовка текстового поля
    window.draw(titleText); // Отрисовка заголовка
    window.draw(text); // Отрисовка текста внутри текстового поля
    window.draw(resultText); // Отрисовка поля с результатом
    window.draw(orientationButton); // Отрисовка кнопки переключения ориентации
    window.draw(orientationButtonText); // Отрисовка текста на кнопке переключения ориентации
}
// Метод для добавления кнопок обхода (Traversal Buttons) в интерфейс
void UI::AddTraversalButtons() {
    float k = 110.f + 3 * 80.f; // Начинаем с позиции ниже существующих кнопок (3 кнопки выше)

    // Цикл для настройки кнопок обхода
    for (int i = 3; i < 6; i++) {
        button[i].setFillColor(sf::Color(255, 0, 255, 150)); // Устанавливаем цвет кнопки с прозрачностью
        button[i].setOutlineColor(sf::Color::Black); // Устанавливаем цвет обводки кнопки в черный
        button[i].setOutlineThickness(2); // Устанавливаем толщину обводки кнопки
        button[i].setSize(sf::Vector2f(140.f, 51.f)); // Устанавливаем размер кнопки
        button[i].setPosition(sf::Vector2f(1300.f, k)); // Устанавливаем позицию кнопки на экране
        k += 80.f; // Увеличиваем вертикальную позицию для следующей кнопки

        // Массив строк для текстов кнопок обхода
        string string2[3] = { "Preorder", "Inorder", "Postorder" };
        buttontext[i].setCharacterSize(19); // Устанавливаем размер шрифта для текста кнопки
        buttontext[i].setPosition(sf::Vector2f(button[i].getPosition().x + 24, button[i].getPosition().y + 15)); // Устанавливаем позицию текста внутри кнопки
        buttontext[i].setString(string2[i - 3]); // Устанавливаем текст для кнопки, используя индекс i - 3 для доступа к массиву string2
        buttontext[i].setFillColor(sf::Color::Black); // Устанавливаем цвет текста кнопки в черный
        buttontext[i].setFont(font); // Устанавливаем шрифт для текста кнопки
    }
}

// Метод для установки текста результата, который будет отображаться на экране
void UI::setResultText(const std::string& result) {
    resultText.setString("Average: " + result); // Устанавливаем строку результата, добавляя текст "Average: "
}

// Метод для добавления кнопки переключения ориентации в интерфейс
void UI::AddOrientationButton() {
    orientationButton.setFillColor(sf::Color(255, 0, 255, 150)); // Устанавливаем цвет кнопки с прозрачностью
    orientationButton.setOutlineColor(sf::Color::Black); // Устанавливаем цвет обводки кнопки в черный
    orientationButton.setOutlineThickness(2); // Устанавливаем толщину обводки кнопки
    orientationButton.setSize(sf::Vector2f(180.f, 51.f)); // Устанавливаем размер кнопки
    orientationButton.setPosition(sf::Vector2f(1300.f, 600.f)); // Устанавливаем позицию кнопки ниже других кнопок

    // Настройка текста для кнопки переключения ориентации
    orientationButtonText.setCharacterSize(19); // Устанавливаем размер шрифта для текста кнопки
    orientationButtonText.setPosition(sf::Vector2f(orientationButton.getPosition().x + 10, orientationButton.getPosition().y + 15)); // Устанавливаем позицию текста внутри кнопки
    orientationButtonText.setString("Toggle Orientation"); // Устанавливаем текст для кнопки
    orientationButtonText.setFillColor(sf::Color::Black); // Устанавливаем цвет текста кнопки в черный
    orientationButtonText.setFont(font); // Устанавливаем шрифт для текста кнопки
}