// user.h

#ifndef USER_H_
#define USER_H_

#include <string>

class Goods;

class User
{
private:
    // constant
    const static int ID_LEN = 6;           // U12345
    const static int MAX_NAME_LEN = 10;    // chinese or engish
    const static int MAX_PWD_LEN = 20;     // lower letter and number
    const static int MAX_PHONE_LEN = 20;   // numbers
    const static int MAX_ADDRESS_LEN = 20; // chinese or english
    const static int MAX_NUM = 20;

    // data
    std::string id;
    std::string username;
    std::string pwd;
    std::string phone;
    std::string address;
    double balance; // one bit near to point

protected:
    double &get_balance() { return balance; }
    const std::string &get_id() const { return id; }

public:
    // constructor
    User(std::string username_,
         std::string pwd_, std::string phone_,
         std::string address_, double balance_);

    // reactive version
    User();

    // 提供一行获取一个User对象
    User(const std::string &line);

    // 提供用户界面选项
    void show_option() const;

    // 注销登录
    void back() const {};

    // 个人信息管理-查看个人信息
    void show_info() const;

    // 个人信息管理-修改个人信息
    void modify_info();

    // 个人信息管理-充值
    void recharge();

    // 提供个人信息管理界面选项
    void show_info_manager() const;

    // 更新缓存的数据
    void update() const;

    friend void trade(User &b, User &s, Goods &tar_goods);
};

// ordinary funtions

#endif