#ifndef _COMPANY_HPP
#define _COMPANY_HPP

#include <string>
#include <vector>

class order;
class shareholder;
class company
{
public:
    std::string get_name();
    company(std::string _name, int _price);
    bool is_user_in_opposite_queue(std::string username, std::string queue_type);
    order *match_in_opposite_queue(std::string queue_type, int shares_count, int shares_price);
    void add_order_to_sales_queue(order *the_order);
    void add_order_to_shop_queue(order *the_order);
    void match_shares(order *the_order, shareholder *seller, shareholder *buyer, int shares_count, int shares_price, std::string type);
    void set_price(int price) { current_price = price; }
    void delete_order_from_queue(order *the_order);
    int get_price();
    void print_sales_queue();
    void print_buy_queue();

private:
    std::string name;
    int current_price;
    int initial_price;
    std::vector<order *> shops_queue;
    std::vector<order *> sales_queue;
    std::vector<order *> arrange_sell_queue(std::vector<order *> unarranged);
    std::vector<order *> arrange_buy_queue(std::vector<order *> unarranged);
    void swap_order(order *(&order1), order *(&order2));
};
#endif