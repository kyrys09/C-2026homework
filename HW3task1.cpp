#include <exception>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Дополнительная команда avg вычисляет средний балл всех лабораторных работ.
// Если журнал пуст, выводит (empty).

class LabError : public std::exception
{
protected:
    std::string message;

public:
    explicit LabError(const std::string &msg) : message(msg) {}

    const char *what() const noexcept override { return message.c_str(); }
};

class ParseError : public LabError
{
public:
    explicit ParseError(const std::string &msg) : LabError(msg) {}
};

class RangeError : public LabError
{
public:
    explicit RangeError(const std::string &msg) : LabError(msg) {}
};

class StateError : public LabError
{
public:
    explicit StateError(const std::string &msg) : LabError(msg) {}
};

struct Record
{
    int id;
    int score;
};

int parseInt(const std::string &s)
{
    std::istringstream iss(s);
    int value;

    if (!(iss >> value))
    {
        throw ParseError("invalid integer");
    }

    iss >> std::ws;

    if (!iss.eof())
    {
        throw ParseError("invalid integer");
    }

    return value;
}

void checkExtraArguments(std::istringstream &iss)
{
    std::string extra;

    if (iss >> extra)
    {
        throw ParseError("too many arguments");
    }
}

void addRecord(std::istringstream &iss, std::vector<Record> &journal)
{
    std::string idStr, scoreStr;

    if (!(iss >> idStr >> scoreStr))
    {
        throw ParseError("not enough arguments");
    }

    int id = parseInt(idStr);
    int score = parseInt(scoreStr);

    checkExtraArguments(iss);

    if (score < 0 || score > 10)
    {
        throw RangeError("score out of range");
    }

    journal.push_back({id, score});
}

void undo(std::vector<Record> &journal)
{
    if (journal.empty())
    {
        throw StateError("nothing to undo");
    }
    journal.pop_back();
}

void printList(const std::vector<Record> &journal)
{
    if (journal.empty())
    {
        std::cout << "(empty)" << '\n';
        return;
    }

    for (std::size_t i = 0; i < journal.size(); i++)
    {
        if (i > 0)
        {
            std::cout << ' ';
        }
        std::cout << journal[i].id << ':' << journal[i].score;
    }

    std::cout << '\n';
}

void average(const std::vector<Record> &journal)
{
    if (journal.empty())
    {
        std::cout << "(empty)" << '\n';
        return;
    }

    int sum = 0;

    for (const Record &record : journal)
    {
        sum += record.score;
    }

    double result = static_cast<double>(sum) / journal.size();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "average: " << result << '\n';
}

bool processCommand(const std::string &line, std::vector<Record> &journal)
{
    std::istringstream iss(line);

    std::string command;

    if (!(iss >> command))
    {
        throw ParseError("empty command");
    }

    if (command == "add")
    {
        addRecord(iss, journal);
    }
    else if (command == "undo")
    {
        checkExtraArguments(iss);
        undo(journal);
    }
    else if (command == "list")
    {
        checkExtraArguments(iss);
        printList(journal);
    }
    else if (command == "avg")
    {
        checkExtraArguments(iss);
        average(journal);
    }
    else if (command == "stop")
    {
        checkExtraArguments(iss);
        return false;
    }
    else
    {
        throw ParseError("unknown command");
    }

    return true;
}

int main()
{
    std::vector<Record> journal;
    std::string line;

    while (std::getline(std::cin, line))
    {
        try
        {
            if (!processCommand(line, journal))
            {
                break;
            }
        }
        catch (const LabError &error)
        {
            std::cout << "error: " << error.what() << '\n';
        }
    }

    return 0;
}