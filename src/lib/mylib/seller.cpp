// seller.cpp

#include "seller.h"
#include <iostream>
#include "globals.h"
#include "goods.h"
#include <sstream>

namespace
{
} // namespace

void Seller::show_option() const
{
    std::cout << "\n====================================================================================\n"
              << "1.发布商品 2.查看发布商品 3.修改商品信息 4.下架商品 5.查看历史订单 6.返回用户主界面\n"
              << "====================================================================================\n\n";
}

void Seller::release() const
{
    std::string name;
    std::cout << "请输入商品名称: ";
    std::getline(std::cin, name);
    std::cout << "请输入商品金额: ";
    double price;
    clear_cin(price);
    std::string desc;
    std::cout << "请输入商品描述: ";
    std::getline(std::cin, desc);
    std::cout << "请确认发布商品的信息无误!\n"
              << "***************************\n"
              << "商品名称: " << name << '\n'
              << "商品金额: " << price << '\n'
              << "商品描述: " << desc << '\n'
              << "***************************\n\n"
              << "您确定要发布该商品吗?(y/n): ";
    char ans;
    clear_cin(ans);
    if (ans == 'y')
    {
        std::stringstream ss;
        print_cur_time(ss);
        Goods g(name, desc, price, get_id(), ss.str(), Goods::ONSALE);
        g.update();
        std::cout << "商品发布成功!\n";
    }
    else
        std::cout << "商品发布失败\n";
}

void Seller::all_goods() const
{
    std::cout << "\n您发布的商品清单如下\n";
    std::cout << std::string(100, '*') << "\n";
    show_split_line(goods[0], 20, {Constants::GOODS::DESC});
    for (auto &line : goods)
        if (get_item(line, Constants::GOODS::SID) == get_id())
            show_split_line(line, 20, {Constants::GOODS::DESC});
    std::cout << std::string(100, '*') << "\n";
}

void Seller::modify_goods() const
{
    std::cout << "***********************\n"
              << "请输入修改商品ID: ";
    std::string id;
    clear_cin(id);
    bool found = false;
    for (auto &line : goods)
        if (get_item(line, Constants::GOODS::MID) == id &&
            get_item(line, Constants::GOODS::SID) == get_id())
        {
            found = true;
            Goods g(line);
            g.modify();
            break;
        }
    if (!found)
        std::cout << "没有找到该商品!\n";
    std::cout << "***********************\n";
}

void Seller::remove_goods() const
{
    std::cout << "请输入下架商品ID: ";
    std::string id;
    clear_cin(id);
    bool found = false;
    for (auto &line : goods)
    {
        if (get_item(line, Constants::GOODS::MID) == id &&
            get_item(line, Constants::GOODS::SID) == get_id())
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
                Goods tar_goods(line);
                tar_goods.shift_status(Goods::REMOVED);
                tar_goods.update();
                std::cout << "下架成功";
                return;
            }
            break;
        }
    }
    if (!found)
        std::cout << "商品未找到\n";
    std::cout << "下架失败\n";
}

void Seller::history() const
{
    std::cout << "\n*************************************\n";
    bool found = false;
    for (auto &line : orders)
    {
        if (get_item(line, Constants::ORDER::SID) == get_id())
        {
            show_split_line(line, 20);
            found = true;
        }
    }
    if (!found)
        std::cout << "还没有历史订单\n";
    std::cout << "*************************************\n";
}