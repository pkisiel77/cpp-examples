#include <deque>
#include <iostream>
#include <queue>
#include <random>
#include <vector>

enum class Direction
{
    Up,
    Down,
    Left,
    Right
};

struct Position
{
    int x;
    int y;
};

Position step(Position position, Direction direction)
{
    switch (direction)
    {
        case Direction::Up:
            return {position.x, position.y - 1};
        case Direction::Down:
            return {position.x, position.y + 1};
        case Direction::Left:
            return {position.x - 1, position.y};
        case Direction::Right:
            return {position.x + 1, position.y};
    }

    return position;
}

int main()
{
    // Generator tworzymy raz, na poczatku programu.
    std::random_device seed;
    std::mt19937 generator(seed());
    std::uniform_int_distribution<int> column(0, 9);

    std::cout << "Losowe kolumny:";
    for (int i = 0; i < 5; i++)
    {
        std::cout << " " << column(generator);
    }
    std::cout << std::endl;

    // Waz: glowa z przodu, ogon z tylu.
    std::deque<Position> snake = {{5, 5}, {4, 5}, {3, 5}};

    Position head = step(snake.front(), Direction::Right);
    snake.push_front(head);
    snake.pop_back();

    std::cout << "Glowa weza: " << snake.front().x << "," << snake.front().y << std::endl;
    std::cout << "Ogon weza: " << snake.back().x << "," << snake.back().y << std::endl;

    // Kolejka priorytetowa: std::greater daje na gorze najmniejsza wartosc.
    std::priority_queue<int, std::vector<int>, std::greater<int>> distances;
    distances.push(7);
    distances.push(2);
    distances.push(5);

    std::cout << "Najblizej: " << distances.top() << std::endl;

    return 0;
}
