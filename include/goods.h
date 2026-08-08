// goods.h

#ifndef GOODS_H_
#define GOODS_H_

#include <string>
#include <iostream>
#include "user.h"
// #include "buyer.h"
// #include "seller.h"

class Goods
{
public:
    enum STATUS
    {
        SOLDOUT,
        REMOVED,
        ONSALE
    };
    // 普通构造函数
    Goods(std::string name_, std::string desc_, double p_,
          std::string s_id, std::string sa_t, STATUS s_);

    // 根据一个行构造对象
    Goods(std::string &line);

    // 根据对象状态更新缓存
    void update() const;

    // 改变销售状态
    void shift_status(STATUS new_sta) { status = new_sta; }

    // 显示详细信息
    void detail() const;

    // 改变商品属性
    void modify();

    friend void trade(User &b, User &s, Goods &tar_goods);

private:
    // class constant
    const static int ID_LEN = 6;
    const static int MAX_NAME_LEN = 10;
    const static int MAX_DESCRIBE_LEN = 100;
    const static int SELLER_ID_LEN = 6;

    const static int MAX_NUM = 200;

    // data members
    std::string id;
    std::string name;
    double price; // precise to next position of point
    std::string describe;
    std::string seller_id;
    std::string onsale_t;
    STATUS status;
    friend class Buyer;
    friend class Seller;
};

#endif