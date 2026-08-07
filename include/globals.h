#ifndef GLOBALS_H_
#define GLOBALS_H_

#include <vector>
#include <string>
#include <iostream>
#include <fstream>

extern std::vector<std::string> users;
extern std::vector<std::string> goods;
extern std::vector<std::string> orders;
extern std::vector<std::string> admins;

// 常量分组
namespace Constants
{
    namespace ADMIN
    {
        enum
        {
            AID = 0,
            ANAME = 1,
            APWD = 2
        };
    }; // namespace ADMIN
    namespace USER
    {
        enum
        {
            UID = 0,
            UNAME = 1,
            UPWD = 2,
            UPHONE = 3,
            UADDRE = 4,
            UBALAN = 5
        };
    } // namespace USER
    namespace GOODS
    {
        enum
        {
            MID = 0,
            GNAME = 1,
            PRICE = 2,
            DESC = 3,
            ONT = 4,
            SID = 5,
            STA = 6
        };
    } // namespace GOODS
    namespace ORDER
    {
        enum
        {
            TID = 0,
            MID = 1,
            AMT = 2,
            SALET = 3,
            BID = 4,
            SID = 5
        };
    } // namespace ORDER
}; // namespace Constants

// 向指定文件写入一个vector
void write_in(const std::vector<std::string> &lines);

// 格式化指定宽度输出一行
void show_split_line(const std::string &line, int width);

// show_split_line的重载,用于排除某些列
void show_split_line(const std::string &line, int width, std::initializer_list<int> ban_list);

// 获取一行的第i个字符串
std::string get_item(const std::string &s, int i);

// 清除指定缓存
void clear_cache(std::vector<std::string> &lines);

// 清除全部缓存
void clear_cache();

// 获取一个新的数字id
std::string get_new_id(const std::vector<std::string> &file);

// 输出当前时间(Y-m-d)
void print_cur_time(std::ostream &os);

// 安全打开文件
std::fstream &open_file(std::fstream &file, const char *filename, const std::ios_base::openmode &mode);

// 清除一行的剩余输入,包括换行符
void eat_line();

// cin并清除末尾输入
template <typename T>
void clear_cin(T &var)
{
    while (!(std::cin >> var))
    {
        std::cin.clear();
        eat_line();
        std::cout << "非法输入\n"
                  << "请重新输入: ";
    }
    eat_line();
}

#endif