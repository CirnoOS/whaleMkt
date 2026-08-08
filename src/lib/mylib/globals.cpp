// globals.cpp

#include "globals.h"
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

namespace
{
    inline bool have(const std::initializer_list<int> list, int tar)
    {
        for (auto &i : list)
            if (i == tar)
                return true;
        return false;
    }

    // 数字id转为字符串
    std::string nid_to_sid(char head, int id)
    {
        std::stringstream ss;
        ss << head << std::setw(5) << std::setfill('0') << id << std::setfill(' ');
        std::string new_id = ss.str();
        return new_id;
    }

} // namespace

std::vector<std::string> users;
std::vector<std::string> goods;
std::vector<std::string> orders;
std::vector<std::string> admins;

void write_in(const std::vector<std::string> &lines)
{
    const char *filename;
    if (&lines == &users)
        filename = "/home/cirno/projects/whaleMkt/data/users";
    else if (&lines == &goods)
        filename = "/home/cirno/projects/whaleMkt/data/goods";
    else if (&lines == &orders)
        filename = "/home/cirno/projects/whaleMkt/data/orders";
    else if (&lines == &admins)
        filename = "/home/cirno/projects/whaleMkt/data/admins";
    std::fstream file;
    open_file(file, filename, std::ios::out | std::ios::trunc);
    for (auto &line : lines)
        if (!line.empty())
            file << line << '\n';
    file.close();
}

void show_split_line(const std::string &line, int width)
{
    std::stringstream ss(line);
    std::string item;
    while (getline(ss, item, ','))
        std::cout << std::left << std::setw(width) << item;
    std::cout << std::endl;
}

std::string get_item(const std::string &s, int i)
{
    std::string item;
    std::stringstream ss(s);
    for (int j = 0; getline(ss, item, ','); ++j)
        if (j == i)
            return item;
    return std::string();
}

// show_split_line的重载,用于排除某些列
void show_split_line(const std::string &line, int width, std::initializer_list<int> ban_list)
{
    std::stringstream ss(line);
    std::string item;
    for (int i = 0; getline(ss, item, ','); ++i)
    {
        if (have(ban_list, i))
            continue;
        std::cout << std::left << std::setw(width) << item;
    }
    std::cout << std::endl;
}

void clear_cache(std::vector<std::string> &lines)
{
    lines.clear();
}

void clear_cache()
{
    users.clear();
    goods.clear();
    orders.clear();
    admins.clear();
}

std::string get_new_id(const std::vector<std::string> &file)
{
    char head;
    if (&file == &users)
        head = 'U';
    else if (&file == &goods)
        head = 'M';
    else if (&file == &orders)
        head = 'T';
    else if (&file == &admins)
        head = 'A';
    auto end_line = *(file.end() - 1);
    int new_id;
    try
    {
        new_id = std::stoi(get_item(end_line, 0).substr(1)) + 1;
    }
    catch (std::invalid_argument)
    {
        new_id = 1;
    }
    return nid_to_sid(head, new_id);
}

void print_cur_time(std::ostream &os)
{
    auto now = std::chrono::system_clock::now();
    time_t now_time_t = std::chrono::system_clock::to_time_t(now);
    tm *local_tm = localtime(&now_time_t);
    os << std::put_time(local_tm, "%Y-%m-%d");
}

std::fstream &open_file(std::fstream &file, const char *filename, const std::ios_base::openmode &mode)
{
    file.open(filename, mode);
    if (!file.is_open())
    {
        std::cerr << "fail to open the file!" << std::endl;
        exit(EXIT_FAILURE);
    }
    return file;
}

void eat_line()
{
    while (std::cin.get() != '\n')
        ;
}