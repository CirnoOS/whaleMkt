// buyer.h

#ifndef BUYER_H_
#define BUYER_H_

#include "user.h"

class Buyer : public User
{
public:
    Buyer(const User &u) : User(u) {}

    // 提供买家界面选项
    void show_option() const;

    // 1.查看商品列表
    void all_goods() const;

    // 2.购买商品
    void buy();

    // 3.搜索商品
    void search() const;

    // 4.查看历史订单
    void history() const;

    // 5.查看商品详细信息
    void detail() const;
};

#endif