// main.cpp

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "color.h"
#include "admin.h"
#include "buyer.h"
#include "goods.h"
#include "order.h"
#include "seller.h"
#include "user.h"
#include "globals.h"

namespace
{
    enum
    {
        U,
        A
    };

    // 获取一个选项
    int get_ans(int beg, int end)
    {
        std::cout << "输入操作：";
        int ans;
        clear_cin(ans);
        if (!std::cin || ans < beg || ans > end)
        {
            std::cout << "这不是有效操作\n";
            std::cin.clear();
            return 0;
        }
        return ans;
    }

    // 把硬盘文件加载到内存
    void load_from_disk()
    {
        clear_cache();
        std::fstream file;
        open_file(file, "./data/users", std::ios::in);
        std::string line;
        while (getline(file, line))
            users.push_back(line);
        file.close();
        open_file(file, "./data/goods", std::ios::in);
        while (getline(file, line))
            goods.push_back(line);
        file.close();
        open_file(file, "./data/orders", std::ios::in);
        while (getline(file, line))
            orders.push_back(line);
        file.close();
        open_file(file, "./data/admins", std::ios::in);
        while (getline(file, line))
            admins.push_back(line);
        file.close();
    }

    // 用户-个人信息管理
    void manage_user_info(User &local_user)
    {
        while (true)
        {
            local_user.show_info_manager();
            int opt = get_ans(1, 4);
            if (opt == 0)
                continue;
            else if (opt == 1)
                break;
            else if (opt == 2)
                local_user.modify_info();
            else if (opt == 3)
                local_user.show_info();
            else if (opt == 4)
                local_user.recharge();
        }
    }

    // 显示主界面并获取用户选项
    int main_interface_ans()
    {
        std::cout << "\n============================================\n"
                  << "1.用户登录 2.用户注册 3.管理员登录 4.退出程序\n"
                  << "============================================\n\n";
        int ans;
        // 处理非法输入
        while (true)
        {
            std::cout << "输入操作：";
            clear_cin(ans);
            if (ans > 4 || ans < 1)
            {
                std::cout << "请输入1-4的数字" << std::endl;
                continue;
            }
            break;
        }
        return ans;
    }

    // 检查密码
    int check_pwd(int option)
    {
        std::string username, pwd;
        std::cout << (option == U ? "请输入用户名：" : "请输入管理员姓名：");
        std::getline(std::cin, username);
        std::cout << "请输入密码：";
        clear_cin(pwd);
        int num = 0;
        for (auto &line : (option == U ? users : admins))
        {
            std::string name_ = get_item(line, Constants::USER::UNAME),
                        pwd_ = get_item(line, Constants::USER::UPWD);
            if (username == name_ && pwd_ == pwd)
            {
                return num;
            }
            ++num;
        }
        std::cout << "\n****** 登录失败! ******\n";
        return -1;
    }

    // 买家操作
    void buyer_operation(User &local_user)
    {
        Buyer local_buyer(local_user);
        while (true)
        {
            local_buyer.show_option();
            int op = get_ans(1, 6);
            if (op == 1)
                local_buyer.all_goods();
            else if (op == 2)
                local_buyer.buy();
            else if (op == 3)
                local_buyer.search();
            else if (op == 4)
                local_buyer.history();
            else if (op == 5)
                local_buyer.detail();
            else if (op == 6)
                break;
        }
    }

    // 卖家操作
    void seller_operation(User &local_user)
    {
        Seller local_seller(local_user);
        while (true)
        {
            local_seller.show_option();
            int op = get_ans(1, 6);
            if (op == 1)
                local_seller.release();
            else if (op == 2)
                local_seller.all_goods();
            else if (op == 3)
                local_seller.modify_goods();
            else if (op == 4)
                local_seller.remove_goods();
            else if (op == 5)
                local_seller.history();
            else
                break;
        }
    } // namespace

    // 用户操作
    void user_operation(User &local_user)
    {
        while (true)
        {
            local_user.show_option();
            int ans = get_ans(1, 4);
            if (ans == 1)
                break;
            else if (ans == 2)
                buyer_operation(local_user);
            else if (ans == 3)
                seller_operation(local_user);
            else if (ans == 4)
                manage_user_info(local_user);
        }
    }

    // 管理员操作
    void admin_operation(Admin &local_admin)
    {
        while (true)
        {
            local_admin.show_option();
            int op = get_ans(1, 7);
            if (op == 1)
                local_admin.all_goods();
            else if (op == 2)
                local_admin.search_goods();
            else if (op == 3)
                local_admin.all_orders();
            else if (op == 4)
                local_admin.all_users();
            else if (op == 5)
                local_admin.remove_user();
            else if (op == 6)
                local_admin.remove_goods();
            else if (op == 7)
                break;
        }
    }
}
int main()
{
    load_from_disk();
    while (true)
    {
        // 处理非法输入
        int ans = main_interface_ans();
        // 用户登录
        if (ans == 1)
        {
            int line_num = check_pwd(U);
            if (line_num < 0)
                continue;
            else // 用户登录成功
            {
                std::cout << "\n****** 登录成功! ******\n";
                User local_user(users[line_num]);
                user_operation(local_user);
            }
        }
        // 用户注册并登录
        else if (ans == 2)
        {
            User local_user;
            user_operation(local_user);
        }
        // 管理员登录
        else if (ans == 3)
        {
            int line_num = check_pwd(A);
            if (line_num < 0)
            {
                std::cout << "\n****** 登录失败! ******\n";
                continue;
            }
            else
            {
                std::cout << "\n****** 登录成功! ******\n";
                Admin local_admin(admins[line_num]);
                admin_operation(local_admin);
            }
        }
        // 退出程序
        else if (ans == 4)
        {
            break;
        }
        // 处理其他异常输入
        else
        {
            std::cout << "没有该操作" << std::endl;
            std::cin.clear();
            continue;
        }
    }
    write_in(users);
    write_in(admins);
    write_in(goods);
    write_in(orders);
}