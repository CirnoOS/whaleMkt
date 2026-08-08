// admin.cpp

#include "admin.h"
#include "globals.h"
#include <iostream>
#include <sstream>
#include <string>
#include <iomanip>

namespace
{
    // 移除某一用户的所有信息
    void rm_all_info(const std::string &tar_uid)
    {
        for (auto &line : users)
            if (tar_uid == get_item(line, Constants::USER::UID))
            {
                line = "";
                break;
            }
        for (auto &line : goods)
            if (tar_uid == get_item(line, Constants::GOODS::SID))
            {
                line = "";
            }
    }

} // namespace

void Admin::show_option() const
{
    std::cout << "==============================================================================================\n"
              << "1.查看所有商品 2.搜索商品 3.查看所有订单 4.查看所有用户 5.删除用户 6.下架商品 7.注销\n"
              << "==============================================================================================\n\n";
}

Admin::Admin(const std::string &line)
    : id(get_item(line, Constants::ADMIN::AID)),
      name(get_item(line, Constants::ADMIN::ANAME)),
      pwd(get_item(line, Constants::ADMIN::APWD)) {}

void Admin::all_goods() const
{
    std::cout << "\n"
              << std::string(100, '*') << "\n";
    for (auto &line : goods)
        show_split_line(line, 15);
    std::cout << "\n"
              << std::string(100, '*') << '\n'
              << std::endl;
}

void Admin::all_orders() const
{
    std::cout << "\n"
              << std::string(100, '*') << "\n";
    for (auto &line : orders)
        show_split_line(line, 20);
    std::cout << "\n"
              << std::string(100, '*') << '\n'
              << std::endl;
}

void Admin::all_users() const
{
    std::cout << "\n"
              << std::string(100, '*') << "\n";
    for (auto &line : users)
        show_split_line(line, 20);
    std::cout << "\n"
              << std::string(100, '*') << '\n'
              << std::endl;
}

void Admin::search_goods() const
{
    std::cout << "请输入商品名称：";
    std::string tar;
    std::getline(std::cin, tar);
    bool found = false;
    std::cout << "\n"
              << std::string(100, '*') << "\n";
    show_split_line(goods[0], 23);
    for (auto &line : goods)
    {
        std::string src = get_item(line, Constants::GOODS::GNAME);
        if (src.find(tar) != std::string::npos)
        {
            show_split_line(line, 20);
            found = true;
        }
    }
    if (!found)
        std::cout << "没有找到您想搜索的商品，即将返回初始页面\n";
    std::cout << "\n"
              << std::string(100, '*') << "\n\n";
}

void Admin::remove_user() const
{
    std::cout << "请输入要删除的用户ID:";
    std::string tar;
    std::getline(std::cin, tar);
    bool found = false;
    for (auto &line : users)
    {
        std::string id, name, phone;
        id = get_item(line, Constants::USER::UID);
        if (id == tar)
        {
            found = true;
            name = get_item(line, Constants::USER::UNAME);
            phone = get_item(line, Constants::USER::UPHONE);
            std::cout << "**************\n"
                      << "用户ID: " << id << '\n'
                      << "用户名: " << name << '\n'
                      << "联系方式: " << phone << '\n'
                      << "**************\n\n"
                      << "请选择 (y/n): ";
            char ans;
            clear_cin(ans);
            if (ans == 'y')
            {
                rm_all_info(id);
                std::cout << "已成功删除\n\n";
                return;
            }
            break;
        }
    }
    if (!found)
        std::cout << "未找到该用户\n";
    std::cout << "删除失败\n\n";
}

void Admin::remove_goods() const
{
    std::cout << "请输入下架商品ID: ";
    std::string id;
    clear_cin(id);
    bool found = false;
    for (auto &line : goods)
    {
        if (get_item(line, Constants::GOODS::MID) == id)
        {
            found = true;
            std::string name = get_item(line, Constants::GOODS::GNAME),
                        price = get_item(line, Constants::GOODS::PRICE),
                        descri = get_item(line, Constants::GOODS::DESC);
            std::cout << "您确定要下架该商品吗?\n\n"
                      << "***********************\n"
                      << "商品ID: " << id << '\n'
                      << "商品名称: " << name << '\n'
                      << "商品金额: " << price << '\n'
                      << "商品描述: " << descri << '\n'
                      << "***********************\n\n";
            char ans;
            std::cout << "请选择 (y/n): ";
            clear_cin(ans);
            if (ans == 'y')
            {
                line = "";
                std::cout << "下架成功\n\n";
                return;
            }
            break;
        }
    }
    if (!found)
        std::cout << "商品未找到\n";
    std::cout << "下架失败\n\n";
}
