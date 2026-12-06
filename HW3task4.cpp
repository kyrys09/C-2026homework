#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <string>

// Дополнительная команда filter_priority k оставляет заявки с priority >= k

struct Request
{
    int id;
    int course;
    int priority;
};

class IsCourse
{
private:
    int course;

public:
    IsCourse(int c) : course(c) {}

    bool operator()(const Request &r) const
    {
        return r.course == course;
    }
};

void filterRequests(
    std::vector<Request> &requests,
    std::function<bool(const Request &)> predicate)
{
    requests.erase(
        std::remove_if(
            requests.begin(),
            requests.end(),
            [predicate](const Request &r)
            {
                return !predicate(r);
            }),
        requests.end());
}

void printRequests(const std::vector<Request> &requests)
{
    for (std::size_t i = 0; i < requests.size(); i++)
    {
        if (i > 0)
        {
            std::cout << " ";
        }

        std::cout << requests[i].id << ":"
                  << requests[i].course << ":"
                  << requests[i].priority;
    }

    std::cout << "\n";
}

int main()
{
    std::vector<Request> requests;
    std::string command;

    while (std::cin >> command)
    {
        if (command == "add")
        {
            Request r;
            std::cin >> r.id >> r.course >> r.priority;
            requests.push_back(r);
        }
        else if (command == "print")
        {
            printRequests(requests);
        }
        else if (command == "filter_course")
        {
            int c;
            std::cin >> c;
            filterRequests(requests, IsCourse(c));
        }
        else if (command == "sort_priority")
        {
            std::sort(
                requests.begin(),
                requests.end(),
                [](const Request &a, const Request &b)
                {
                    return a.priority > b.priority;
                });
        }
        else if (command == "filter_priority")
        {
            int k;
            std::cin >> k;

            filterRequests(requests, [k](const Request &r)
                           { return r.priority >= k; });
        }
        else if (command == "quit")
        {
            break;
        }
        else
        {
            std::cout << "error\n";
        }
    }

    return 0;
}