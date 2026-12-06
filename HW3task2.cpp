#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <concepts>

// Использую concept Printable и Comparable для проверки возможности вывода
// и сравнения. Pair не должен компилироваться, например, для Pair<std::vector<int>, int>,
// так как std::vector<int> нельзя вывести через <<
// Метод swap_parts() меняет местами значения пары

template <typename T>
concept Printable = requires(std::ostream &out, const T &value) {
    out << value;
};

template <typename T>
concept Comparable = requires(const T &a, const T &b) {
    { a == b } -> std::convertible_to<bool>;
};

template <typename T1, typename T2>
    requires Printable<T1> && Printable<T2> &&
             Comparable<T1> && Comparable<T2>
class Pair
{
public:
    T1 first;
    T2 second;

    Pair(const T1 &a, const T2 &b)
    {
        first = a;
        second = b;
    }

    bool operator==(const Pair &other) const
    {
        return (first == other.first && second == other.second);
    }

    friend std::ostream &operator<<(std::ostream &out, const Pair &p)
    {
        out << "(" << p.first << ", " << p.second << ")";
        return out;
    }

    Pair<T2, T1> swap_parts() const
    {
        return Pair<T2, T1>(second, first);
    }
};

template <typename T1, typename T2>
void print_journal(const std::vector<Pair<T1, T2>> &journal)
{
    for (std::size_t i = 0; i < journal.size(); i++)
    {
        if (i > 0)
        {
            std::cout << " ";
        }
        std::cout << journal[i];
    }
    std::cout << "\n";
}

template <typename T1, typename T2>
bool find_pair(const std::vector<Pair<T1, T2>> &journal,
               const T1 &value)
{
    for (const auto &p : journal)
    {
        if (p.first == value)
        {
            std::cout << p << "\n";
            return true;
        }
    }

    return false;
}

template <typename T1, typename T2>
void compare_pairs(const std::vector<Pair<T1, T2>> &journal,
                   int i, int j)
{
    if (i < 0 || j < 0 ||
        i >= static_cast<int>(journal.size()) ||
        j >= static_cast<int>(journal.size()))
    {
        std::cout << "error\n";
        return;
    }

    if (journal[i] == journal[j])
    {
        std::cout << "equal\n";
    }
    else
    {
        std::cout << "not equal\n";
    }
}

int main()
{
    std::vector<Pair<std::string, int>> room;
    std::vector<Pair<int, std::string>> course;
    std::string line;

    while (std::getline(std::cin, line))
    {
        std::istringstream input(line);
        std::string command;
        input >> command;

        if (command == "quit")
        {
            break;
        }

        else if (command == "put")
        {
            std::string journal;
            input >> journal;

            if (journal == "room")
            {
                std::string name;
                int aud;

                if (!(input >> name >> aud))
                {
                    std::cout << "error\n";
                    continue;
                }

                room.push_back(Pair<std::string, int>(name, aud));
            }

            else if (journal == "course")
            {
                int slot;
                std::string title;

                if (!(input >> slot >> title))
                {
                    std::cout << "error\n";
                    continue;
                }

                course.push_back(Pair<int, std::string>(slot, title));
            }

            else
            {
                std::cout << "error\n";
            }
        }

        else if (command == "print")
        {
            std::string journal;
            input >> journal;

            if (journal == "room")
            {
                print_journal(room);
            }

            else if (journal == "course")
            {
                print_journal(course);
            }

            else
            {
                std::cout << "error\n";
            }
        }

        else if (command == "find")
        {
            std::string journal;
            input >> journal;

            if (journal == "room")
            {
                std::string name;

                if (!(input >> name))
                {
                    std::cout << "error\n";
                    continue;
                }

                if (!find_pair(room, name))
                {
                    std::cout << "error\n";
                }
            }

            else
            {
                std::cout << "error\n";
            }
        }

        else if (command == "eq")
        {
            std::string journal;
            int i, j;

            if (!(input >> journal >> i >> j))
            {
                std::cout << "error\n";
                continue;
            }

            if (journal == "room")
            {
                compare_pairs(room, i, j);
            }

            else if (journal == "course")
            {
                compare_pairs(course, i, j);
            }

            else
            {
                std::cout << "error\n";
            }
        }

        else
        {
            std::cout << "error\n";
        }
    }

    return 0;
}