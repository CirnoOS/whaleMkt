// buyer.cpp

#include "buyer.h"
#include <iostream>
#include "globals.h"
#include <chrono>
#include <ctime>
#include "goods.h"

namespace
{
} // namespace

void Buyer::show_option() const
{
    std::cout << "\n====================================================================================\n"
              << "1.查看商品列表 2.购买商品 3.搜索商品 4.查看历史订单 5.查看商品详细信息 6.返回用户主界面\n"
              << "====================================================================================\n\n";
}

void Buyer::all_goods() const
{
    std::cout << std::string(100, '*') << "\n";
    bool found = false;
    show_split_line(goods[0], 22, {Constants::GOODS::DESC, Constants::GOODS::STA});
    for (auto &line : goods)
    {
        if (get_item(line, Constants::GOODS::STA) == "销售中")
        {
            show_split_line(line, 20, {Constants::GOODS::DESC, Constants::GOODS::STA});
            found = true;
        }
    }
    if (!found)
        std::cout << "没有在销售的商品\n";
    std::cout << std::string(100, '*') << "\n\n";
}

void Buyer::buy()
{
    std::cout << "\n请输入商品ID: ";
    std::string id;
    clear_cin(id);
    bool found = false;
    std::cout << "\n******************************\n"
              << "交易提醒！\n";
    for (auto &line : goods)
    {
        if (get_item(line, Constants::GOODS::MID) == id)
        {
            found = true;
            Goods tar_goods(line);
            for (auto &line : users)
                if (get_item(line, Constants::USER::UID) == tar_goods.seller_id)
                {
                    User s(line);
                    trade(*this, s, tar_goods);
                    break;
                }
            break;
        }
    }
    if (!found)
        std::cout << "商品不存在\n";
    std::cout << "******************************\n";
}

void Buyer::search() const
{
    std::cout << "\n*************************************\n";
    std::cout << "请输入商品名称: ";
    std::string tar_goods;
    std::getline(std::cin, tar_goods);
    bool found = false;
    show_split_line(goods[0], 22, {Constants::GOODS::DESC, Constants::GOODS::ONT, Constants::GOODS::SID, Constants::GOODS::STA});
    for (auto &line : goods)
        if (get_item(line, Constants::GOODS::GNAME).find(tar_goods) != std::string::npos &&
            get_item(line, Constants::GOODS::STA) == "销售中")
            show_split_line(line, 20, {Constants::GOODS::DESC, Constants::GOODS::ONT, Constants::GOODS::SID, Constants::GOODS::STA});
    if (!found)
        std::cout << "没有找到该商品\n";
    std::cout << "*************************************\n";
}

void Buyer::history() const
{
    std::cout << '\n'
              << std::string(100, '*') << '\n';
    bool found = false;
    show_split_line(orders[0], 22);
    for (auto &line : orders)
        if (get_item(line, Constants::ORDER::BID) == get_id())
        {
            found = true;
            show_split_line(line, 20);
        }
    if (!found)
        std::cout << "还没有历史订单\n";
    std::cout << std::string(100, '*') << "\n\n";
}

void Buyer::detail() const
{
    std::cout << "请输入您想查看的商品ID: ";
    std::string tar_id;
    clear_cin(tar_id);
    std::cout << "\n*************************************\n";
    bool found = false;
    for (auto &line : goods)
    {
        if (get_item(line, Constants::GOODS::MID) == tar_id)
        {
            found = true;
            Goods tar_goods(line);
            tar_goods.detail();
            break;
        }
    }
    if (!found)
        std::cout << "未找到该商品\n";
    std::cout << "*************************************\n\n";
}
