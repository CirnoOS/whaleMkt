// seller.h
#ifndef SELLER_H_
#define SELLER_H_

#include "user.h"

class Seller : public User
{
public:
    Seller(User &u) : User(u) {}

    // 提供卖家界面选项(1-6)
    void show_option() const;

    // 1.发布商品
    void release() const;

    // 2.查看发布商品
    void all_goods() const;

    // 3.修改商品信息
    void modify_goods() const;

    // 4.下架商品
    void remove_goods() const;

    // 5.查看历史订单
    void history() const;
};

#endif