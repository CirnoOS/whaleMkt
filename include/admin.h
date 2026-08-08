// admin.h

#ifndef ADMIN_H_
#define ADMIN_H_

#include <string>

class Admin
{
private:
    std::string id;
    std::string name;
    std::string pwd;

public:
    Admin(std::string id_, std::string name_,
          std::string pwd_) : id(id_), name(name_), pwd(pwd_) {}

    // 根据一个字符串行构造管理员对象
    Admin(const std::string &line);

    // 提供管理员用户界面选项
    void show_option() const;

    // 1.查看所有商品
    void all_goods() const;

    // 2.搜索商品
    void search_goods() const;

    // 3.查看所有订单
    void all_orders() const;

    // 4.查看所有用户
    void all_users() const;

    // 5.移除用户
    void remove_user() const;

    // 6.移除商品
    void remove_goods() const;

    // 7.注销登录
};

#endif