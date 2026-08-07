// goods.cpp

#include "goods.h"
#include "globals.h"
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>

namespace
{
    // 输出状态
    std::ostream &operator<<(std::ostream &os, const Goods::STATUS &s)
    {
        if (s == Goods::STATUS::ONSALE)
            os << "销售中";
        else if (s == Goods::STATUS::SOLDOUT)
            os << "已售出";
        else
            os << "已下架";
        return os;
    }
}

Goods::Goods(std::string name_, std::string desc_, double p_,
             std::string s_id, std::string sa_t,
             STATUS s_) : name(name_), describe(desc_),
                          seller_id(s_id), onsale_t(sa_t),
                          price(p_), status(s_), id(get_new_id(goods)) {}

void Goods::update() const
{
    bool found = false;
    for (auto &line : goods)
    {
        if (get_item(line, Constants::GOODS::MID) == id)
        {
            found = true;
            std::stringstream ss;
            ss << id << ','
               << name << ','
               << std::fixed << std::setprecision(1) << price << ','
               << describe << ','
               << onsale_t << ','
               << seller_id << ','
               << status;
            line = ss.str();
            break;
        }
    }
    if (!found)
    {
        std::stringstream ss;
        ss << id << ','
           << name << ','
           << std::fixed << std::setprecision(1) << price << ','
           << describe << ','
           << onsale_t << ','
           << seller_id << ','
           << status;
        std::string new_line = ss.str();
        goods.push_back(new_line);
    }
}

Goods::Goods(std::string &line)
    : id(get_item(line, Constants::GOODS::MID)),
      name(get_item(line, Constants::GOODS::GNAME)),
      price(std::stod(get_item(line, Constants::GOODS::PRICE))),
      describe(get_item(line, Constants::GOODS::DESC)),
      onsale_t(get_item(line, Constants::GOODS::ONT)),
      seller_id(get_item(line, Constants::GOODS::SID))
{
    auto sta = get_item(line, Constants::GOODS::STA);
    if (sta == "销售中")
        status = ONSALE;
    else if (sta == "已售出")
        status = SOLDOUT;
    else
        status = REMOVED;
}

void Goods::detail() const
{
    std::cout << "名称: " << name << '\n'
              << "价格: " << std::fixed << std::setprecision(1) << price << '\n'
              << "描述: " << describe << '\n'
              << "上架时间: " << onsale_t << '\n'
              << "卖家ID: " << seller_id << '\n'
              << "商品状态: " << status << std::endl;
}

void trade(User &b, User &s, Goods &tar_goods)
{
    std::cout << "交易时间: ";
    print_cur_time(std::cout);
    std::cout << "\n交易金额：" << tar_goods.price << "元\n";
    if (b.get_balance() >= tar_goods.price)
    {
        b.get_balance() -= tar_goods.price;
        s.get_balance() += tar_goods.price;
        tar_goods.shift_status(Goods::STATUS::SOLDOUT);
        // 向数据库写入新交易
        std::stringstream ss;
        ss << get_new_id(orders) << ','
           << tar_goods.id << ','
           << tar_goods.price << ',';
        print_cur_time(ss);
        ss << ','
           << b.get_id() << ','
           << s.get_id();
        orders.push_back(ss.str());
        std::cout << "交易成功\n";
        b.update();
        s.update();
        tar_goods.update();
        std::cout << "当前余额: " << b.get_balance() << "元\n";
    }
    else
    {
        std::cout << "余额不足\n"
                  << "交易失败\n";
    }
}

void Goods::modify()
{
    std::cout << "请输入修改商品属性(1.价格 2.描述): ";
    int ans;
    clear_cin(ans);
    Goods ori(*this);
    if (ans == 1)
    {
        std::cout << "请输入修改后的价格: ";
        clear_cin(price);
    }
    else if (ans == 2)
    {
        std::cout << "请输入修改后的商品描述: ";
        std::getline(std::cin, describe);
    }
    else
    {
        std::cout << "没有对应的商品属性,修改失败!\n";
        return;
    }
    std::cout << "请确认修改后的商品信息!\n\n";
    std::cout << "***********************\n";
    detail();
    std::cout << "***********************\n";
    std::cout << "确认修改?(y/n): ";
    char opt;
    clear_cin(opt);
    if (opt == 'y')
    {
        std::cout << "修改成功!\n";
        update();
    }
    else
    {
        std::cout << "取消修改!\n";
    }
}