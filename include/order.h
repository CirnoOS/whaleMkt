// order.h

#ifndef ORDER_H_
#define ORDER_H_

#include <string>

class Order
{
private:
    // constant
    const static int ID_LEN = 6; // T12345
    const static int GOODS_ID_LEN = 6;
    const static int SELLER_ID_LEN = 6;
    const static int BBUYER_ID_LEN = 6;
    const static int MAX_NUM = 2000;

    // data
    std::string id;
    std::string goods_id;
    std::string seller_id;
    std::string buyer_id;
    std::string order_t;
    double amount;

public:
};

#endif