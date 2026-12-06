
#include <iostream>
#include <string>
#include <cstring>
#include <map>
#include <utility>

// Copy-and-swap используется в операторе копирующего присваивания
// Move-and-swap используется в операторе перемещающего присваивания
// При move a a содержимое объекта остаётся без изменений

class Draft
{
private:
    char *data;
    std::size_t size;
    std::size_t capacity;

    void swap(Draft &other)
    {
        char *tempData = data;
        data = other.data;
        other.data = tempData;

        std::size_t tempSize = size;
        size = other.size;
        other.size = tempSize;

        std::size_t tempCapacity = capacity;
        capacity = other.capacity;
        other.capacity = tempCapacity;
    }

public:
    Draft()
    {
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    ~Draft()
    {
        delete[] data;
    }

    Draft(const Draft &other)
    {
        size = other.size;
        capacity = other.size;

        if (size == 0)
        {
            data = nullptr;
        }
        else
        {
            data = new char[capacity + 1];

            for (std::size_t i = 0; i < size; i++)
            {
                data[i] = other.data[i];
            }

            data[size] = '\0';
        }
    }

    Draft &operator=(const Draft &other)
    {
        Draft temp(other);
        swap(temp);
        return *this;
    }

    Draft(Draft &&other) noexcept
    {
        data = other.data;
        size = other.size;
        capacity = other.capacity;

        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    Draft &operator=(Draft &&other) noexcept
    {
        Draft temp(std::move(other));
        swap(temp);
        return *this;
    }

    void append(const char *s)
    {
        std::size_t len = std::strlen(s);

        if (size + len > capacity)
        {
            std::size_t newCapacity = capacity;

            if (newCapacity == 0)
            {
                newCapacity = 1;
            }

            while (newCapacity < size + len)
            {
                newCapacity *= 2;
            }

            char *newData = new char[newCapacity + 1];

            for (std::size_t i = 0; i < size; i++)
            {
                newData[i] = data[i];
            }

            for (std::size_t i = 0; i < len; i++)
            {
                newData[size + i] = s[i];
            }

            newData[size + len] = '\0';

            delete[] data;
            data = newData;
            capacity = newCapacity;
        }
        else
        {
            for (std::size_t i = 0; i < len; i++)
            {
                data[size + i] = s[i];
            }

            data[size + len] = '\0';
        }

        size += len;
    }

    void append(const std::string &s)
    {
        append(s.c_str());
    }

    void clear()
    {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    friend std::ostream &operator<<(std::ostream &out, const Draft &draft)
    {
        if (draft.size == 0)
        {
            out << "(empty)";
        }
        else
        {
            out << draft.data;
        }

        return out;
    }
};

int main()
{
    std::map<std::string, Draft> drafts;
    std::string command;

    while (std::cin >> command)
    {
        if (command == "new")
        {
            std::string name;
            std::cin >> name;
            drafts[name].clear();
        }
        else if (command == "append")
        {
            std::string name, text;
            std::cin >> name >> text;

            if (drafts.find(name) != drafts.end())
            {
                drafts[name].append(text);
            }
        }
        else if (command == "copy")
        {
            std::string dst, src;
            std::cin >> dst >> src;

            if (drafts.find(dst) != drafts.end() &&
                drafts.find(src) != drafts.end())
            {
                drafts[dst] = drafts[src];
            }
        }
        else if (command == "move")
        {
            std::string dst, src;
            std::cin >> dst >> src;

            if (drafts.find(dst) != drafts.end() &&
                drafts.find(src) != drafts.end())
            {
                drafts[dst] = std::move(drafts[src]);
            }
        }
        else if (command == "show")
        {
            std::string name;
            std::cin >> name;

            if (drafts.find(name) != drafts.end())
            {
                std::cout << drafts[name] << '\n';
            }
        }
        else if (command == "quit")
        {
            break;
        }
    }

    return 0;
}
