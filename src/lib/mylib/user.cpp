// user.cpp

#include "user.h"
#include "globals.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <cctype>
#include <vector>

// temporary functions, only for this file
namespace
{
    // 处理输入用户名
    void check_username(const char *prompt, std::string &name, int limit)
    {
        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, name);
            // 处理用户名长度超限
            if (name.size() > limit)
            {
                std::cout << "用户名过长\n";
                continue;
            }
            // 检验重名
            bool ok = true;
            for (auto &line : users)
            {
                if (name == get_item(line, 1))
                {
                    std::cout << "该用户名已存在\n";
                    ok = false;
                    break;
                }
            }
            if (ok)
                break;
        }
    }

    // 处理输入联系方式
    void check_phone(const char *prompt, std::string &phone, int limit)
    {
        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, phone);
            if (phone.size() > limit)
            {
                std::cout << "电话号码过长\n";
                continue;
            }
            bool ok = true;
            for (auto &ch : phone)
            {
                if (!isdigit(ch))
                {
                    std::cout << "含有非数字字符\n";
                    ok = false;
                    break;
                }
            }
            if (ok)
                break;
        }
    }

    // 处理输入地址
    void check_address(const char *prompt, std::string &address, int limit)
    {
        while (true)
        {
            std::cout << prompt;
            std::getline(std::cin, address);
            if (address.size() > limit)
            {
                std::cout << "电话号码过长\n";
                continue;
            }
            break;
        }
    }

    // 处理询问存款
    void check_balance(const char *prompt, double &balance)
    {
        while (true)
        {
            std::cout << prompt;
            clear_cin(balance);
            if (!std::cin)
            {
                std::cout << "非法输入\n";
                std::cin.clear();
                eat_line();
                continue;
            }
            if (balance < 0)
            {
                std::cout << "不能为负数\n";
                continue;
            }
            break;
        }
    }
} // namespace

// class method
User::User(std::string username_,
           std::string pwd_, std::string phone_,
           std::string address_,
           double balance_) : username(username_), id(get_new_id(users)),
                              phone(phone_), pwd(pwd_),
                              balance(balance_), address(address_) {}

User::User()
{
    std::string name;
    std::string pwd;
    std::string phone;
    std::string address;
    double balance = 0;
    check_username("请输入用户名(最大10个字符): ", name, User::MAX_NAME_LEN);

    // 处理不合规密码
    while (true)
    {
        std::cout << "请输入密码(最大20个字符): ";
        clear_cin(pwd);
        if (pwd.size() > MAX_PWD_LEN)
        {
            std::cout << "密码过长\n";
            continue;
        }
        break;
    }

    // 处理联系方式
    check_phone("请输入电话号码(最大20个字符): ", phone, User::MAX_PHONE_LEN);

    // 处理地址
    check_address("请输入地址(最大20个字符): ", address, User::MAX_ADDRESS_LEN);

    // 询问存款
    check_balance("请输入存款(输入正数): ", balance);

    // 找到新的uid编号
    std::string new_id = get_new_id(users);
    // 构造对象
    this->id = new_id;
    this->username = name;
    this->pwd = pwd;
    this->phone = phone;
    this->address = address;
    this->balance = balance;
    update();
}

User::User(const std::string &line)
    : id(get_item(line, Constants::USER::UID)),
      username(get_item(line, Constants::USER::UNAME)),
      pwd(get_item(line, Constants::USER::UPWD)),
      phone(get_item(line, Constants::USER::UPHONE)),
      address(get_item(line, Constants::USER::UADDRE)),
      balance(std::stod(get_item(line, Constants::USER::UBALAN))) {}

void User::show_option() const
{
    std::cout << "\n================================================\n"
              << "1.注销登录 2.我是买家 3.我是卖家 4.个人信息管理\n"
              << "================================================\n\n";
}

void User::show_info_manager() const
{
    std::cout << "\n================================================\n"
              << "1.返回用户主界面 2.修改信息 3.查看信息 4.充值\n"
              << "================================================\n\n";
}

void User::show_info() const
{
    std::cout << "\n*******************\n"
              << "用户名: " << username << '\n'
              << "联系方式: " << phone << '\n'
              << "地址: " << address << '\n'
              << "钱包余额: " << balance << '\n'
              << "*******************\n\n";
}

void User::modify_info()
{
    int choice;
    std::fstream file;
    while (true)
    {
        std::cout << "\n请选择要修改的属性（1.用户名 2.联系方式 3.地址）：";
        clear_cin(choice);
        if (!std::cin)
        {
            std::cin.clear();
            std::cout << "请输入1-3的数字\n";
            continue;
        }
        if (choice > 3 || choice < 1)
        {
            std::cout << "没有该选项\n";
            continue;
        }
        break;
    }
    switch (choice)
    {
    case 1:
        check_username("请输入修改后的用户名: ", username, User::MAX_NAME_LEN);
        break;
    case 2:
        check_phone("请输入修改后的联系方式: ", phone, User::MAX_PHONE_LEN);
        break;
    case 3:
        check_address("请输入修改后的地址: ", address, User::MAX_ADDRESS_LEN);
        break;
    }

    // 修改数据库中的数据
    update();
}

void User::recharge()
{
    double amount;
    while (true)
    {
        std::cout << "\n请输入充值数目：";

        clear_cin(amount);
        if (!std::cin)
        {
            std::cout << "非法输入\n";
            std::cin.clear();
            continue;
        }
        if (amount < 0)
        {
            std::cout << "不能是负数\n";
            continue;
        }
        break;
    }
    balance += amount;
    update();
    std::cout << "充值成功!\n\n";
}

void User::update() const
{
    bool found = false;
    for (auto &line : users)
    {
        if (get_item(line, Constants::USER::UID) == id)
        {
            found = true;
            std::stringstream ss;
            ss << id << ','
               << username << ','
               << pwd << ','
               << phone << ','
               << address << ','
               << std::fixed << std::setprecision(1) << balance;
            line = ss.str();
            break;
        }
    }
    if (!found)
    {
        std::stringstream ss;
        ss << id << ','
           << username << ','
           << pwd << ','
           << phone << ','
           << address << ','
           << std::fixed << std::setprecision(1) << balance;
        users.push_back(ss.str());
    }
}

// ordinary funtions